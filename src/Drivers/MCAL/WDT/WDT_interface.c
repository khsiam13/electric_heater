/*
 * WDT_interface.c
 *
 * Created: 07/10/2023 16:13:46
 *  Author: AMIT
 */ 
#include "../../LIB/BIT_MATH.h"
#include "../../LIB/STD_TYPE.h"
#include "WDT_private.h" 
#include "WDT_interface.h"



void WDT_Vid_Enable(u8 copy_u8_time){
	
	 /* select prescaler ---> time */
	WDTCR_REG  &=0b11111000 ; 
	WDTCR_REG|=copy_u8_time ; 
	/* WDT enable  */
	SET_BIT(WDTCR_REG,3) ; 
	
	
}

void WDT_Vid_Disable(void){
	
	 WDTCR_REG|=1<<3 | 1<<4 ;  // disable WDT 
	// CLR_BIT(WDTCR_REG,3) ; 
	 WDTCR_REG=0x00 ; 
	
}