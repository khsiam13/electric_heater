
#include "../../LIB/STD_TYPE.h" 
#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/Vector_Num.h"
#include "../GIE/GIE_interface.h"
#include "TIMER2_private.h" 
#include "TIMER2_interface.h" 
/*
 FS=16MH 
 Prescaler=64 
 
 timer_overflow= 1.024 ; 

 */

void (*TIM2_CTC_Callback)(void)=null ; 
void (*TIM2_OVI_Callback)(void)=null ; 
void TIM2_Vid_CTC_Init(void){
    
	 /* select CTC MODE  */
	SET_BIT(TIM2_TCCR2_REG,3) ; 
CLR_BIT(TIM2_TCCR2_REG,6) ;
     /* SET OCR_REG  */
	    TIM2_OCR2_REG= TIM2_OCR_VAL ; 
       /*  enable GIE*/
       GIE_Vid_Enable() ;
	/*  ENABLE PIE( ctc interrupt) */
	  SET_BIT(TIM2_TIMSK_REG,1) ;
	
}

void TIM2_Vid_start(u8 copy_u16_prescaler){
	
	TIM2_TCCR2_REG &=0b11111000 ; 
	TIM2_TCCR2_REG |=copy_u16_prescaler ; 	
	//TCCR0_REG=copy_u16_prescaler ; 
}

void TIM2_Vid_Stope(void){
	
	TIM2_TCCR2_REG=0x00 ;
}

void TIM2_Vid_OVInterrupt_Enable(void) {
	
	/* ENABLE GLOBAL INTERRUPT (GIE) */
	GIE_Vid_Enable() ; 
	/* enbale timer interrupt (PIE) */
	SET_BIT(TIM2_TIMSK_REG,6) ; 
	
	
}

void TIM2_Vid_Delayms(u32 copy_u32_delay){
	
	u32 Loc_u32_count=0 ; 
	
	copy_u32_delay=copy_u32_delay/1.024 ; 
	
	TIM2_TCCR2_REG=0x03 ;  // timer start ( prescaler 64) 
	
	while(Loc_u32_count< copy_u32_delay){
		
		Loc_u32_count++ ; 
		while(GET_BIT(TIM2_TIFR_REG,0)==0) ;  // POLLING overflow flag 
		SET_BIT(TIM2_TIFR_REG,0) ;  // clr flag
		
	}
	TIM2_TCCR2_REG=0x00 ; 
	//Loc_u32_count=0; 
	
}
void TIM2_Vid_Fast_PWM(u8 copy_u8_duty){
	
	/* select prescaler  */
	
	TIM2_Vid_start(TIM2__64_prescaling) ; 
	
	/* fast pwm  */ 
	SET_BIT(TIM2_TCCR2_REG,3) ; 
	SET_BIT(TIM2_TCCR2_REG,6) ; 
	/* non inverting mode  */
	CLR_BIT(TIM2_TCCR2_REG,4) ; 
	SET_BIT(TIM2_TCCR2_REG,5) ;
	
	TIM2_OCR2_REG=copy_u8_duty*2.56 ; 
	
	while(GET_BIT(TIM2_TIFR_REG,1)==0) ; 
	SET_BIT(TIM2_TIFR_REG,1) ; 
	
	
	
	
	
}
void TIM2_Vid_SetCallBack(u8 copy_u8_mode , void(*ptr)(void))
{
	if(copy_u8_mode==TIM2_OVI_MODE){
		
		TIM2_OVI_Callback=ptr ; 
	}
	else if(copy_u8_mode==TIM2_CTC_MODE){
		
		TIM2_CTC_Callback=ptr ; 
	}
}

void __vector_5 (void) __attribute__ ((signal,used, externally_visible)) ;
void __vector_5 (void)
{
	TIM2_OVI_Callback();
}

void __vector_4 (void) __attribute__ ((signal,used, externally_visible)) ;
void __vector_4 (void)
{
	TIM2_CTC_Callback(); 
}