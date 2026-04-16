/*
 * ADC_private.h
 *
 * Created: 16/09/2023 16:59:52
 *  Author: AMIT
 */ 


#ifndef ADC_PRIVATE_H_
#define ADC_PRIVATE_H_



#define  ADMUX_REG  *((volatile u8*)0x27) 
#define  ADCSRA_REG *((volatile u8*)0x26)
#define  ADC_REG    *((volatile u16*)0x24) // ADCL + ADCH 


#endif /* ADC_PRIVATE_H_ */