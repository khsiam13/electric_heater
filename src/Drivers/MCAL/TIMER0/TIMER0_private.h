/*
 * TIMER0_private.h
 *
 * Created: 23/09/2023 14:56:41
 *  Author: AMIT
 */ 


#ifndef TIMER0_PRIVATE_H_
#define TIMER0_PRIVATE_H_

#define TIM0_TCCR0_REG   *((volatile u8*)0x53)
#define TIM0_TCNT0_REG   *((volatile u8*)0x52) 
#define TIM0_OCR0_REG     *((volatile u8*)0x5C) 
#define TIM0_TIMSK_REG   *((volatile u8*)0x59) 
#define TIM0_TIFR_REG    *((volatile u8*)0x58) 


#endif /* TIMER0_PRIVATE_H_ */