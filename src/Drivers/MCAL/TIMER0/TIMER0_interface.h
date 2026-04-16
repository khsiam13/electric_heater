/*
 * TIMER0_interface.h
 *
 * Created: 23/09/2023 16:52:13
 *  Author: AMIT
 */ 


#ifndef TIMER0_INTERFACE_H_
#define TIMER0_INTERFACE_H_


#define	 TIM0_TIMER_STOPE       0
#define  TIM0_No_prescaling     1 
#define  TIM0__8_prescaling     2
#define  TIM0__64_prescaling    3 
#define  TIM0__256_prescaling   4 
#define  TIM0__1024_prescaling  5 


/*  OCR VAL  */

#define  TIM0_OCR_VAL     250



#define TIM0_OVI_MODE     1 

#define TIM0_CTC_MODE     2 


void TIM0_Vid_Delayms(u32 copy_u32_delay) ;

void TIM0_Vid_SetCallBack(u8 copy_u8_mode , void(*ptr)(void)) ; 
void TIM0_Vid_start(u8 copy_u8_prescaler) ;  
void TIM0_Vid_Stope(void) ;  
void TIM0_Vid_OVInterrupt_Enable(void) ; 
void TIM0_Vid_CTC_Init(void) ; 
void TIM0_Vid_Fast_PWM(u8 copy_u8_duty) ; 
#endif /* TIMER0_INTERFACE_H_ */