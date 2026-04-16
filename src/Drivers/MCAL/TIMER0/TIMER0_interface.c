/*
 * TIMER0_interface.c
 *
 * Created: 23/09/2023 16:52:36
 *  Author: AMIT
 */ 
#include "../../LIB/STD_TYPE.h" 
#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/Vector_Num.h"
#include "../GIE/GIE_interface.h"
#include "TIMER0_private.h" 
#include "TIMER0_interface.h" 
/*
 FS=16MH 
 Prescaler=64 
 
 timer_overflow= 1.024 ; 

 */

void (*TIM0_CTC_Callback)(void)=null ; 
void (*TIM0_OVI_Callback)(void)=null ; 
void TIM0_Vid_CTC_Init(void){
    
	 /* select CTC MODE  */
	SET_BIT(TIM0_TCCR0_REG,3) ; 
CLR_BIT(TIM0_TCCR0_REG,6) ;
     /* SET OCR_REG  */
	    TIM0_OCR0_REG= TIM0_OCR_VAL ; 
       /*  enable GIE*/
       GIE_Vid_Enable() ;
	/*  ENABLE PIE( ctc interrupt) */
	  SET_BIT(TIM0_TIMSK_REG,1) ;
	
}

void TIM0_Vid_start(u8 copy_u16_prescaler){
	
	TIM0_TCCR0_REG &=0b11111000 ; 
	TIM0_TCCR0_REG |=copy_u16_prescaler ; 	
	//TCCR0_REG=copy_u16_prescaler ; 
}

void TIM0_Vid_Stope(void){
	
	TIM0_TCCR0_REG=0x00 ;
}

void TIM0_Vid_OVInterrupt_Enable(void) {
	
	/* ENABLE GLOBAL INTERRUPT (GIE) */
	GIE_Vid_Enable() ; 
	/* enbale timer interrupt (PIE) */
	SET_BIT(TIM0_TIMSK_REG,0) ; 
	
	
}

void TIM0_Vid_Delayms(u32 copy_u32_delay){
	
	u32 Loc_u32_count=0 ; 
	
	copy_u32_delay=copy_u32_delay/1.024 ; 
	
	TIM0_TCCR0_REG=0x03 ;  // timer start ( prescaler 64) 
	
	while(Loc_u32_count< copy_u32_delay){
		
		Loc_u32_count++ ; 
		while(GET_BIT(TIM0_TIFR_REG,0)==0) ;  // POLLING overflow flag 
		SET_BIT(TIM0_TIFR_REG,0) ;  // clr flag
		
	}
	TIM0_TCCR0_REG=0x00 ; 
	//Loc_u32_count=0; 
	
}
void TIM0_Vid_Fast_PWM(u8 copy_u8_duty){
	
	/* select prescaler  */
	
	TIM0_Vid_start(TIM0__64_prescaling) ; 
	
	/* fast pwm  */ 
	SET_BIT(TIM0_TCCR0_REG,3) ; 
	SET_BIT(TIM0_TCCR0_REG,6) ; 
	/* non inverting mode  */
	CLR_BIT(TIM0_TCCR0_REG,4) ; 
	SET_BIT(TIM0_TCCR0_REG,5) ;
	
	TIM0_OCR0_REG=copy_u8_duty*2.56 ; 
	
	while(GET_BIT(TIM0_TIFR_REG,1)==0) ; 
	SET_BIT(TIM0_TIFR_REG,1) ; 
	
	
	
	
	
}
void TIM0_Vid_SetCallBack(u8 copy_u8_mode , void(*ptr)(void))
{
	if(copy_u8_mode==TIM0_OVI_MODE){
		
		TIM0_OVI_Callback=ptr ; 
	}
	else if(copy_u8_mode==TIM0_CTC_MODE){
		
		TIM0_CTC_Callback=ptr ; 
	}
}

void __vector_11 (void) __attribute__ ((signal,used, externally_visible)) ;
void __vector_11 (void)
{
	TIM0_OVI_Callback();
}

void __vector_10 (void) __attribute__ ((signal,used, externally_visible)) ;
void __vector_10 (void)
{
	TIM0_CTC_Callback(); 
}