/* Includes */
#include "Drivers/LIB/BIT_MATH.h"
#include "Drivers/LIB/STD_TYPE.h"
#include "Drivers/LIB/Vector_Num.h"
#include "Drivers/MCAL/DIO/DIO_interface.h"
#include "Drivers/MCAL/TIMER0/TIMER0_interface.h"
#include "Drivers/MCAL/TIMER2/TIMER2_interface.h"
#include "Drivers/MCAL/EXIT/EXIT_interface.h"
#include "Drivers/MCAL/TWI/TWI_interface.h"
#include "Drivers/MCAL/GIE/GIE_interface.h"
#include "Drivers/HAL/EEPROM/EEPROM_interface.h"
#include "Drivers/HAL/LM35/LM35.h"
#include "Drivers/HAL/SSD/SSD.h"

/* Defining Ports and Pins */
#define ON_OFF_PORT      PORTD
#define ON_OFF           PIN2
#define UP_BTN_PORT      PORTD
#define UP_BTN           PIN3
#define DOWN_BTN_PORT    PORTB
#define DOWN_BTN         PIN2
#define LM35_PORT        PORTA
#define LM35_CHANNEL     PIN7
#define ELEMENT_LED_PORT PORTD
#define ELEMENT_LED      PIN4
#define SEG_PORT         PORTA
#define SEG_CONTROL_PORT PORTB
#define SEG_LS_CONTROL   PIN0
#define SEG_MS_CONTROL   PIN1    

/* Defining Constants */
#define INITIAL_TEMP 60
#define MAX_TEMP     75
#define MIN_TEMP     35
#define TEMP_STEP    5
#define TIM0_WAIT    391
#define TIM2_WAIT    3907
#define READINGS_NUM 10

/* Global Variables */
/* flags */
volatile u8  powerState    = 0;
volatile u8  onFlag        = 0;
volatile u8  tempModeState = 0;
volatile u8  tempReadState = 0;
volatile u8  heating       = 0;
volatile u8  cooling       = 0;
volatile u8  currentSSD    = 0;
volatile u8  blinkSSD      = 0; 
/* counters */
volatile u16 tim0Count     = 0;
volatile u16 tim2Count     = 0;
/* holding and processing data */
volatile u8  temp;
volatile u8  tempReadings[READINGS_NUM];
volatile u8  readingsPointer = 0;

/* Functions Prototypes */
void power          (void);
void tempModeIntUp  (void);
void tempModeIntDown(void);
void upTemp         (void);
void downTemp       (void);
void measureTemp    (void);
void turnTimer0On   (void);
void turnTimer0Off  (void);
void processElements(void);
void heatingElement (void);
void coolingElement (void);
void blinkLed       (void);
void turnTimer2On   (void);
void turnTimer2Off  (void);
void turnSegOff     (void);
void switchSeg      (u16 t);
u16  calculateAvg   (void);
u8   getMS          (u16 num);
u8   getLS          (u16 num);

/* main function */
int main()
{
    /* DIO configurations */
    DIO_Vid_Set_Pin_Dir(ON_OFF_PORT, ON_OFF, INPUT);
    DIO_Vid_Set_Pin_Dir(UP_BTN_PORT, UP_BTN, INPUT);
    DIO_Vid_Set_Pin_Dir(DOWN_BTN_PORT, DOWN_BTN, INPUT);
    DIO_Vid_Set_Pin_Dir(LM35_PORT, LM35_CHANNEL, INPUT); 
    DIO_Vid_Set_Pin_Dir(ELEMENT_LED_PORT, ELEMENT_LED, OUTPUT);
    DIO_Vid_Set_Pin_Dir(SEG_CONTROL_PORT, SEG_LS_CONTROL, OUTPUT); 
    DIO_Vid_Set_Pin_Dir(SEG_CONTROL_PORT, SEG_MS_CONTROL, OUTPUT);

    /* Enable external interrupts */
    EXT_Vid_Interrupt_Init();
    /* INT 0 */
    EXT_Vid_Set_CallBack0(power);
    EXT_Vid_Interrupt0();
    /* INT 1 */
    EXT_Vid_Set_CallBack1(tempModeIntUp);
    EXT_Vid_Interrupt1();
    /* INT 2 */
    EXT_Vid_Set_CallBack2(tempModeIntDown);
    EXT_Vid_Interrupt2();

    /* configure TWI for EEPROM */
    TWI_Vid_Master_Init(0);

    /* save initial temp. in EEPROM */
    EEPROM_Vid_Send_Data(0, INITIAL_TEMP);

    /* configure timer 0 for measuring temp. */
    TIM0_Vid_SetCallBack(TIM0_OVI_MODE, measureTemp);
    TIM0_Vid_OVInterrupt_Enable(); 

    /* configure timer 2 for Element LED */
    TIM2_Vid_SetCallBack(TIM2_OVI_MODE, blinkLed);
    TIM2_Vid_OVInterrupt_Enable(); 

    /* configure LM35 sensor */
    LM35_voidInit();

    /* configure SSD */
    SSD_voidInit(SEG_PORT);

    while(1)
    {
        if(powerState)
        {
            /* if the heater is turned on */

            /* This condition ensures that the timers start only once when heater is turned on */
            if(!onFlag)
            {
                /* start timer0 */
                turnTimer0On();
                turnTimer2On();
                onFlag = 1;
            }

            /* This condition is responsible for reading the saved temp once as soon as the heater turns on */
            if(!tempReadState) 
            {
                /* receive last saved temp. */
                temp = EEPROM_u8_Recive_Data(0);
                tempReadState = 1;
            }
        }
        else
        {
            /* if the heater is turned off, turn off everything and re-initialize flags to 0 */
            onFlag = 0; heating = 0; cooling = 0;
            turnTimer0Off();
            turnTimer2Off();
            turnSegOff();
            DIO_Vid_Set_Pin_Val(ELEMENT_LED_PORT, ELEMENT_LED, LOW);
        }
    }
    return 0;
}

/* Functions' implementations */

/* 
This is the interrupt handler of the on/off button 
*/
void power(void)
{
    if(powerState)
        tempReadState = 0;
    powerState = !powerState;
}

/* 
This is the interrupt handler of the up button 
*/
void tempModeIntUp(void)
{
    /* if the heater is turned off, do nothing */
    if(powerState)
    {
        /* the first click, puts the heater into temp. reading mode */
        if(tempModeState)
        {
            upTemp();
            tempModeState = 0;
        }   
        else
        {
            tempModeState = 1;
        } 
    }
}

/* 
This is the interrupt handler of the down button 
*/
void tempModeIntDown(void)
{
    /* if the heater is turned off, do nothing */
    if(powerState)
    {
        /* the first click, puts the heater into temp. reading mode */
        if(tempModeState)
        {
            downTemp();
            tempModeState = 0;
        }   
        else
        {
            tempModeState = 1;
        } 
    }
}

/* 
This is the function that increases the set temp. 
and saves the new temp. into the EEPROM 
*/
void upTemp(void)
{
    if(temp < MAX_TEMP)
        temp += TEMP_STEP;
    EEPROM_Vid_Send_Data(0, temp);
}

/* 
This is the function that decreases the set temp. and saves 
the new temp. into the EEPROM 
*/
void downTemp(void)
{
    if(temp > MIN_TEMP)
        temp -= TEMP_STEP;
    EEPROM_Vid_Send_Data(0, temp);
}

/* 
Timer 0 interrupt handler. runs every 100 ms. it is responsible for reading the 
sensor's temp. and switch the SSD's control so that they look like they are both turned
on at the same time 
*/  
void measureTemp(void)
{
    u16 sensorTemp;
    if(tim0Count == TIM0_WAIT)
    {
        TIM0_Vid_Stope();

        /* 
        if heater is in the temp. reading mode, don't read from the sensor and 
        show the set temp. on the SSD 
        */
        if(tempModeState)
        {
            if(blinkSSD)
            {
                switchSeg(temp);
            }
            else 
            {
                turnSegOff();
            }
        }
        else 
        {
            /* interfacing with LM35 */
            sensorTemp = LM35_u16GetTemp(LM35_CHANNEL);
            switchSeg(sensorTemp);

            tempReadings[readingsPointer++] = sensorTemp;
            if(readingsPointer == READINGS_NUM)
            {
                processElements();
                readingsPointer = 0;
            }
        }
        turnTimer0On();
    }   
    tim0Count++;
}

/*
This is the function that handles which element should be turned on
*/
void processElements(void)
{
    u16 tempAvg = calculateAvg();
    if(tempAvg >= (temp + TEMP_STEP))
    {
        coolingElement();
    }
    else if(tempAvg <= (temp - TEMP_STEP))
    {
        heatingElement();
    }
    else 
    {
        heating = 0; cooling = 0;
        DIO_Vid_Set_Pin_Val(ELEMENT_LED_PORT, ELEMENT_LED, LOW);
    }
}

/*
A function to turn on timer0
*/
void turnTimer0On(void)
{
    tim0Count = 0;
    TIM0_Vid_start(TIM0__8_prescaling);
}

/*
A function to turn off timer0
*/
void turnTimer0Off(void)
{
    for(u8 i = 0; i < READINGS_NUM; i++)
    {
        tempReadings[i] = 0;
    }
    readingsPointer = 0;
    TIM0_Vid_Stope();
}

/*
This is the function that tells the system that the the heating element 
is turned on
*/
void heatingElement(void)
{
    if(!heating)
    {
        heating = 1; cooling = 0;
        DIO_Vid_Set_Pin_Val(ELEMENT_LED_PORT, ELEMENT_LED, LOW);
    }
}

/*
This is the function that tells the system that the the cooling element 
is turned on
*/
void coolingElement(void)
{
    if(!cooling)
    {
        heating = 0; cooling = 1;
        DIO_Vid_Set_Pin_Val(ELEMENT_LED_PORT, ELEMENT_LED, HIGH);
    }
}

/*
This is timer2 interrupt handler function. every one second, it 
toggles the heating element led if the heating element is turned
on. It also ensures that the SSD blinks every second if the temp.
mode is set.
*/
void blinkLed(void)
{
    static u8 flag = 0;
    if(tim2Count == TIM2_WAIT)
    {
        turnTimer2Off();

        if(heating)
        {
            flag = !flag;
            DIO_Vid_Set_Pin_Val(ELEMENT_LED_PORT, ELEMENT_LED, flag);
        }

        blinkSSD = !blinkSSD;

        turnTimer2On();
    }   
    tim2Count++;
}

/*
A function to turn on timer2
*/
void turnTimer2On(void)
{
    tim2Count = 0;
    TIM2_Vid_start(TIM2__8_prescaling);
}

/*
A function to turn off timer2
*/
void turnTimer2Off(void)
{
    TIM2_Vid_Stope();
}

/*
A function to turn off SSD
*/
void turnSegOff(void)
{
    /* note that this first line is to escape any short circuit from taking place */
    SSD_voidDisplayDigit(SEG_PORT, SSD_LIMIT);
    DIO_Vid_Set_Pin_Val(SEG_CONTROL_PORT, SEG_LS_CONTROL, LOW);
    DIO_Vid_Set_Pin_Val(SEG_CONTROL_PORT, SEG_MS_CONTROL, LOW);
}

/*
The function that switches between the two SSD and shows the 
number passed into the argument
*/
void switchSeg(u16 t)
{
    SSD_voidDisplayDigit(SEG_PORT, SSD_LIMIT);
    if(currentSSD)
    {
        DIO_Vid_Set_Pin_Val(SEG_CONTROL_PORT, SEG_MS_CONTROL, HIGH);
        DIO_Vid_Set_Pin_Val(SEG_CONTROL_PORT, SEG_LS_CONTROL, LOW);
        SSD_voidDisplayDigit(SEG_PORT, getMS(t));
    }
    else 
    {
        DIO_Vid_Set_Pin_Val(SEG_CONTROL_PORT, SEG_MS_CONTROL, LOW);
        DIO_Vid_Set_Pin_Val(SEG_CONTROL_PORT, SEG_LS_CONTROL, HIGH);
        SSD_voidDisplayDigit(SEG_PORT, getLS(t));
    }
    currentSSD = !currentSSD;
}

/* This function calculates the average of the last 10 readings from the sensor */
u16 calculateAvg(void)
{
    u16 sum = 0;
    for(u8 i = 0; i < READINGS_NUM; i++)
    {
        sum += tempReadings[i];
    }
    return sum/READINGS_NUM;
}

/* a function that returns the most significant digit in a 2 digit number */
u8 getMS(u16 num)
{
    return num/10;
}

/* a function that returns the least significant digit in a 2 digit number */
u8 getLS(u16 num)
{
    return num%10;
}