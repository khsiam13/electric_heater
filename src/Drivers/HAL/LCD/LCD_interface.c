/*
 * LCD_interface.c
 *
 * Created: 01/09/2023 17:28:43
 *  Author: AMIT
 */ 
#include "../../LIB/STD_TYPE.h" 
#include "../../LIB/BIT_MATH.h" 
#include "../../MCAL/DIO/DIO_interface.h" 
#include "LCD_interface.h" 
#include "LCD_config.h" 
#include <util/delay.h> 

#define  F_CPU 16000000UL 

#define   DATA_LENGTH   4 
static void SHData(u8 copy_u8_data){
	               
	u8 Loc_u8_LCD_PIN[4]={LCD_D4_PIN,LCD_D5_PIN,LCD_D6_PIN,LCD_D7_PIN} ; 
	u8 Loc_u8_in=0 ; 
	for(Loc_u8_in=0;Loc_u8_in<DATA_LENGTH;Loc_u8_in++){
	
	   DIO_Vid_Set_Pin_Val(LCD_DPORT,Loc_u8_LCD_PIN[Loc_u8_in],GET_BIT(copy_u8_data,Loc_u8_in)) ;
	}	
	
	
	
}

void Send_Enable(){
	  DIO_Vid_Set_Pin_Val(LCD_CPORT,LCD_EN_PIN,HIGH) ;
	  _delay_ms(2) ;
	  DIO_Vid_Set_Pin_Val(LCD_CPORT,LCD_EN_PIN,LOW) ;
}
void LCD_Vid_Send_Command(u8 copy_u8_command){
	
	/* SET RS --> low  to send command  */
	DIO_Vid_Set_Pin_Val(LCD_CPORT,LCD_RS_PIN,LOW) ;
	/* SET RW --->LOW TO write in LCD  */
	DIO_Vid_Set_Pin_Val(LCD_CPORT,LCD_RW_PIN,LOW) ;
	#if LCD_MODE== FOUR_BIT 
	  /*SEND HSB command  */
	 SHData(copy_u8_command>>4) ;  
	   Send_Enable() ;
	   /*SEND LSB command  */
	    SHData(copy_u8_command) ;
	    Send_Enable() ;
	 #elif LCD_MODE == EIGHT_BIT  
	/* SEND Command  */ 
	DIO_Vid_Set_Port_Val(LCD_DPORT,copy_u8_command) ; 

    /*  send enable  */   
       Send_Enable() ;
	#endif 
	
	
}

void LCD_Vid_Send_Data(u8 copy_u8_data){
	/* SET RS --> low  to send command  */
	DIO_Vid_Set_Pin_Val(LCD_CPORT,LCD_RS_PIN,HIGH) ;
	/* SET RW --->LOW TO write in LCD  */
	DIO_Vid_Set_Pin_Val(LCD_CPORT,LCD_RW_PIN,LOW) ;
	#if LCD_MODE== FOUR_BIT
	/*SEND HSB command  */
	SHData(copy_u8_data>>4) ;
	Send_Enable() ;
	/*SEND LSB command  */
	SHData(copy_u8_data) ;
	Send_Enable() ;
	#elif LCD_MODE == EIGHT_BIT
	/* SEND Command  */
	DIO_Vid_Set_Port_Val(LCD_DPORT,copy_u8_data) ;

	/*  send enable  */
	Send_Enable() ;
	#endif
}

void LCD_Vid_Init(void){
	
	_delay_ms(40);
	
	#if LCD_MODE == FOUR_BIT 
	/* send function set ( N=1---> ENABLE 2 LINE / F=0 font(5*7) */
	SHData(0b0010) ;
	Send_Enable() ; 
	SHData(0b0010) ;
	Send_Enable() ;
	SHData(0b1000) ; 
	Send_Enable() ;
	
	#elif LCD_MODE ==EIGHT_BIT
	/* send function set ( N=1---> ENABLE 2 LINE / F=0 font(5*7) */
	LCD_Vid_Send_Command(0b00111000) ; 
	#endif
	/*display on/ off control  */
	LCD_Vid_Send_Command(0b00001100) ;
	/*  send CLR */
	LCD_Vid_Send_Command(0x01) ; 
	
}

void LCD_Send_String(u8 *copy_u8_char){
	u8 Loc_u8_in=0 ; 
	
	while(copy_u8_char[Loc_u8_in]!='\0'){
		
		LCD_Vid_Send_Data(copy_u8_char[Loc_u8_in]) ; 
		
		Loc_u8_in ++ ;
	}
}

void  LCD_Vid_GOTOXY(u8 copy_u8_x , u8 copy_u8_y) {
	
	u8 Loc_u8_AddDDRAM=0 ; 
	
	if(copy_u8_y==0){
		Loc_u8_AddDDRAM = copy_u8_x  ;
		
	}
	else if(copy_u8_y==1){
             Loc_u8_AddDDRAM = copy_u8_x + 0x40 ;		
	}
	/*        Loc_u8_AddDDRAM =  copy_u8_x +   copy_u8_y * 0x40 */
	
	/* set ddram address */
	
	SET_BIT(Loc_u8_AddDDRAM,7) ; 
	LCD_Vid_Send_Command(Loc_u8_AddDDRAM) ; 
	
}

void LCD_Vid_draw_data( u8 copy_u8_pattern , u8 * copy_u8_data,u8 copy_u8_x , u8 copy_u8_y){
	
	/*  cal CGRAM address */
	u8 Loc_u8AddCGRAM=copy_u8_pattern*8 ; 
	u8 Loc_u8_in=0 ; 
	/*  set CGRAM */ 
	CLR_BIT(Loc_u8AddCGRAM,7) ; 
	SET_BIT(Loc_u8AddCGRAM,6) ; 
	LCD_Vid_Send_Command(Loc_u8AddCGRAM) ; 
	
	/* draw data in CGRAM  */
	for(Loc_u8_in=0 ;Loc_u8_in<8;Loc_u8_in++ ){
		
		
		LCD_Vid_Send_Data(copy_u8_data[Loc_u8_in]) ; 
	}
	/*  SET DDRAM TO Display  */
	
	LCD_Vid_GOTOXY(copy_u8_x,copy_u8_y) ; 
	
	LCD_Vid_Send_Data(copy_u8_pattern) ;
	
	
	
	
	
}

void LCD_Vid_Send_number(u32 data){
	
	s8 i=0;
	u8 array[10] ;
	
	if(data==0){
		
		LCD_Vid_Send_Data('0') ;
		return ;
	}
	for(i=0; data!=0 ;i++){
		
		array[i]= data % 10 + 48 ;
		data /= 10 ;
		
	}
	i-- ;
	while(i >= 0){
		
		LCD_Vid_Send_Data(array[i]) ;
		i-- ;
		
	}
}