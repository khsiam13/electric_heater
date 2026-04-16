/*
 * TIMER1_interface.c
 *
 * Created: 06/10/2023 14:46:29
 *  Author: AMIT
 */ 
#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/STD_TYPE.h"
#include "TIMER1_private.h"
#include "TIMER1_interface.h"


void TIMER1_Vid_ICR_FastPWM_Init(void){
	
	/* fast pwm oc1a :non-inverting mode */
	        SET_BIT(TCCR1A_REG,7) ; 
	        CLR_BIT(TCCR1A_REG,6) ; 
	 /* mode: fastpwm : ICR1 */
	   CLR_BIT(TCCR1A_REG,0) ; 
	   SET_BIT(TCCR1A_REG,1) ; 
	   SET_BIT(TCCR1B_REG,3) ;
	   SET_BIT(TCCR1B_REG,4) ;
	   
	   /* SET ICR1 VAL  */
	   ICR_REG=40000 ; 
	 OCR1A_REG=2000 ;  // set compare reg 
	 
	 /*set prescaler : 8 */
	  CLR_BIT(TCCR1B_REG,0) ; 
	  SET_BIT(TCCR1B_REG,1) ; 
	  CLR_BIT(TCCR1B_REG,2) ; 
	
	
}

void TIMER1_Vid_SetCompareVal(u32 copy_u32_val){
	
	OCR1A_REG=copy_u32_val ; 
}
