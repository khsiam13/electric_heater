/*
 * ADC_interface.c
 *
 * Created: 16/09/2023 17:00:14
 *  Author: AMIT
 * v : v1
 */		

#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/STD_TYPE.h"
#include "../../LIB/Vector_Num.h"
#include "ADC_private.h"
#include "ADC_interface.h"


void ADC_Vid_Init(void){
	
	/* Select prescaler */
	
	ADCSRA_REG &=0b11111000 ; 
	ADCSRA_REG|=PRESCALER  ;
	/*  select AVCC  */
	CLR_BIT(ADMUX_REG,7) ; 
	SET_BIT(ADMUX_REG,6)  ;
	
	/*  ENABLE ADC */
	SET_BIT(ADCSRA_REG,7) ;
	
}

u16 ADC_u16_Read( u8 copy_u8_ch){
	
	ADMUX_REG &=0b11100000 ; 
	ADMUX_REG |=copy_u8_ch;
	
	SET_BIT(ADCSRA_REG,6) ;  // START conversion 
	
	while(GET_BIT(ADCSRA_REG,4)==0) ; 
	
	 // clr flag by writing 1 
	 SET_BIT(ADCSRA_REG,4) ; 
	 
	 return ADC_REG    ; 

	
}


