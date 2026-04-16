/*
 * EXIT_interface.c
 *
 * Created: 09/09/2023 16:21:35
 *  Author: AMIT
 */ 
#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/STD_TYPE.h" 
#include "../GIE/GIE_interface.h"  
#include "../DIO/DIO_interface.h"
#include "EXIT_interface.h"
#include "EXIT_private.h" 


/* Pointer to function  */

void(*ptr_int0)(void) ; 
void(*ptr_int1)(void) ; 
void(*ptr_int2)(void) ; 

void EXT_Vid_Interrupt_Init() {
	
	#if SENSE_CONTROL == LOW_LEVEL 
	         /* INT1  */
	     CLR_BIT(MCUCR_REG,ISC11) ; 
		 CLR_BIT(MCUCR_REG,ISC10) ;
		        /* INT0*/
		   CLR_BIT(MCUCR_REG,ISC01) ;
		   CLR_BIT(MCUCR_REG,ISC00) ;
    #elif 	SENSE_CONTROL == ANY_LOGIC_CHANGE 
	         	    /* INT1  */
	         	 CLR_BIT(MCUCR_REG,ISC11) ;
	         	 SET_BIT(MCUCR_REG,ISC10) ;
	         	    /* INT0*/
	         	    CLR_BIT(MCUCR_REG,ISC01) ;
	         	    SET_BIT(MCUCR_REG,ISC00) ;
		#elif SENSE_CONTROL == FALLING_EDGE
		                  /* INT1  */
		         SET_BIT(MCUCR_REG,ISC11) ;
		          CLR_BIT(MCUCR_REG,ISC10) ;
		    /* INT0*/
		    SET_BIT(MCUCR_REG,ISC01) ;
		    CLR_BIT(MCUCR_REG,ISC00) ;
			/* INT2*/
			CLR_BIT(MCUCSR_REG,ISC2)  ;
			
			#elif SENSE_CONTROL==RISING_EDGE
	
	           /* INT1  */
	           SET_BIT(MCUCR_REG,ISC11) ;
	           SET_BIT(MCUCR_REG,ISC10) ;
	           /* INT0*/
	           SET_BIT(MCUCR_REG,ISC01) ;
	           SET_BIT(MCUCR_REG,ISC00) ;
	           /* INT2*/
	           SET_BIT(MCUCSR_REG,ISC2)  ;
	 #endif
}

void EXT_Vid_Interrupt0(){
	 /* enable global interrupt */
		GIE_Vid_Enable(); 
	/*enable INT0 */
	SET_BIT(GICR_REG,INT_0) ; 

	
	
}

void EXT_Vid_Interrupt1(){
	 /* enable global interrupt */
		GIE_Vid_Enable(); 
	/*enable INT0 */
	SET_BIT(GICR_REG,INT_1) ; 

	
	
}

void EXT_Vid_Interrupt2(){
	 /* enable global interrupt */
		GIE_Vid_Enable(); 
	/*enable INT0 */
	SET_BIT(GICR_REG,INT_2) ; 

	
	
}

void EXT_Vid_Set_CallBack0(void(*ptr_set_callback)(void)){
	
	   ptr_int0= ptr_set_callback ; 
	
}

void EXT_Vid_Set_CallBack1(void(*ptr_set_callback)(void)){
	
	   ptr_int1= ptr_set_callback ; 
	
}

void EXT_Vid_Set_CallBack2(void(*ptr_set_callback)(void)){
	
	   ptr_int2= ptr_set_callback ; 
	
}

/* ISR0 */
void __vector_1 (void) __attribute__ ((signal,used, externally_visible)); 
void __vector_1 (void)
{
	ptr_int0();
}

/* ISR1 */
void __vector_2 (void) __attribute__ ((signal,used, externally_visible));
void __vector_2 (void)
{
	ptr_int1();
}

/* ISR2 */
void __vector_3 (void) __attribute__ ((signal,used, externally_visible));
void __vector_3 (void)
{
	ptr_int2();
}