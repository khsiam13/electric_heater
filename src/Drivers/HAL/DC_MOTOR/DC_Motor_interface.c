/*
 * DC_Motor_interface.c
 *
 * Created: 30/09/2023 15:31:24
 *  Author: AMIT
 */ 
#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/STD_TYPE.h" 
#include "../../MCAL/DIO/DIO_interface.h" 
#include "DC_Motor_config.h" 
#include "DC_Motor_interface.h"

void DCMOTOR_Vid_Forward(void){
	
	/* SET MOTOR DIR  */
	DIO_Vid_Set_Pin_Dir(DCMOTOR_EN_PORT,DCMOTOR_EN_PIN,OUTPUT) ; 
	DIO_Vid_Set_Pin_Dir(DCMOTOR_H1_PORT,DCMOTOR_H1_PIN,OUTPUT) ; 
    DIO_Vid_Set_Pin_Dir(DCMOTOR_H2_PORT,DCMOTOR_H2_PIN,OUTPUT) ;
	
	/* SET VAL  */
	DIO_Vid_Set_Pin_Val(DCMOTOR_EN_PORT,DCMOTOR_EN_PIN,HIGH) ; 
    DIO_Vid_Set_Pin_Val(DCMOTOR_H1_PIN,DCMOTOR_H1_PIN,HIGH) ;
    DIO_Vid_Set_Pin_Val(DCMOTOR_H2_PIN,DCMOTOR_H2_PIN,LOW) ;
	
	

	
	
	
}

void DCMOTOR_Vid_Revers(void){
	
	/* SET MOTOR DIR  */
	DIO_Vid_Set_Pin_Dir(DCMOTOR_EN_PORT,DCMOTOR_EN_PIN,OUTPUT) ;
	DIO_Vid_Set_Pin_Dir(DCMOTOR_H1_PORT,DCMOTOR_H1_PIN,OUTPUT) ;
	DIO_Vid_Set_Pin_Dir(DCMOTOR_H2_PORT,DCMOTOR_H2_PIN,OUTPUT) ;
	
	/* SET VAL  */
	DIO_Vid_Set_Pin_Val(DCMOTOR_EN_PORT,DCMOTOR_EN_PIN,HIGH) ;
	DIO_Vid_Set_Pin_Val(DCMOTOR_H1_PIN,DCMOTOR_H1_PIN,LOW) ;
	DIO_Vid_Set_Pin_Val(DCMOTOR_H2_PIN,DCMOTOR_H2_PIN,HIGH) ;
	
	
}

void DCMOTOR_Vid_STOP(void) {
	
	/* SET MOTOR DIR  */
	DIO_Vid_Set_Pin_Dir(DCMOTOR_EN_PORT,DCMOTOR_EN_PIN,OUTPUT) ;
	DIO_Vid_Set_Pin_Dir(DCMOTOR_H1_PORT,DCMOTOR_H1_PIN,OUTPUT) ;
	DIO_Vid_Set_Pin_Dir(DCMOTOR_H2_PORT,DCMOTOR_H2_PIN,OUTPUT) ;
	
	/* SET VAL  */
	DIO_Vid_Set_Pin_Val(DCMOTOR_EN_PORT,DCMOTOR_EN_PIN,LOW) ;
	DIO_Vid_Set_Pin_Val(DCMOTOR_H1_PIN,DCMOTOR_H1_PIN,LOW) ;
	DIO_Vid_Set_Pin_Val(DCMOTOR_H2_PIN,DCMOTOR_H2_PIN,LOW) ;
	
}