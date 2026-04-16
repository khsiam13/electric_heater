
#include "../../LIB/STD_TYPE.h"
#include "../../LIB/BIT_MATH.h"
#include "../../MCAL/DIO/DIO_interface.h"
#include "SSD.h"

/* These values are for common cathode 7seg */
static const u8 Digits[SSD_LIMIT] =   {
                            0b00111111,
                            0b00000110,
                            0b01011011,
                            0b01001111,
                            0b01100110,
                            0b01101101,
                            0b01111101,
                            0b00000111,
                            0b01111111,
                            0b01101111
                        };

void SSD_voidInit(u8 copy_u8Port)
{
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN0, OUTPUT);
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN1, OUTPUT);
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN2, OUTPUT);
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN3, OUTPUT);
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN4, OUTPUT);
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN5, OUTPUT);
    DIO_Vid_Set_Pin_Dir(copy_u8Port, PIN6, OUTPUT);
}

void SSD_voidDisplayDigit(u8 copy_u8Port, u8 copy_u8Digit)
{
    if(copy_u8Digit < SSD_LIMIT)
    {
        /* note we are using common anode, hence the not before the value */
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN0, !GET_BIT(Digits[copy_u8Digit], 0));
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN1, !GET_BIT(Digits[copy_u8Digit], 1));
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN2, !GET_BIT(Digits[copy_u8Digit], 2));
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN3, !GET_BIT(Digits[copy_u8Digit], 3));
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN4, !GET_BIT(Digits[copy_u8Digit], 4));
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN5, !GET_BIT(Digits[copy_u8Digit], 5));
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN6, !GET_BIT(Digits[copy_u8Digit], 6));
    }
    else 
    { 
        /* if common cathode was connected, the LOW must be HIGH in the following */
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN0, LOW);
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN1, LOW);
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN2, LOW);
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN3, LOW);
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN4, LOW);
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN5, LOW);
        DIO_Vid_Set_Pin_Val(copy_u8Port, PIN6, LOW);
    }
}