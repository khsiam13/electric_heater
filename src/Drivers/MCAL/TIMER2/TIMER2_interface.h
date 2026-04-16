
#ifndef TIMER2_INTERFACE_H_
#define TIMER2_INTERFACE_H_


#define	 TIM2_TIMER_STOPE       0
#define  TIM2_No_prescaling     1 
#define  TIM2__8_prescaling     2
#define  TIM2__64_prescaling    3 
#define  TIM2__256_prescaling   4 
#define  TIM2__1024_prescaling  5 


/*  OCR VAL  */

#define  TIM2_OCR_VAL     250



#define TIM2_OVI_MODE     1 

#define TIM2_CTC_MODE     2 


void TIM2_Vid_Delayms(u32 copy_u32_delay) ;

void TIM2_Vid_SetCallBack(u8 copy_u8_mode , void(*ptr)(void)) ; 
void TIM2_Vid_start(u8 copy_u8_prescaler) ;  
void TIM2_Vid_Stope(void) ;  
void TIM2_Vid_OVInterrupt_Enable(void) ; 
void TIM2_Vid_CTC_Init(void) ; 
void TIM2_Vid_Fast_PWM(u8 copy_u8_duty) ; 
#endif 