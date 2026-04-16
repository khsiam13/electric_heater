
#ifndef TIMER2_PRIVATE_H_
#define TIMER2_PRIVATE_H_

#define TIM2_TCCR2_REG   *((volatile u8*)0x45)
#define TIM2_TCNT2_REG   *((volatile u8*)0x44) 
#define TIM2_OCR2_REG     *((volatile u8*)0x43) 
#define TIM2_TIMSK_REG   *((volatile u8*)0x59) 
#define TIM2_TIFR_REG    *((volatile u8*)0x58) 


#endif /* TIMER0_PRIVATE_H_ */