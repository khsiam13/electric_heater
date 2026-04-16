/*
 * ADC_interface.h
 *
 * Created: 16/09/2023 16:52:39
 *  Author: AMIT
 */ 


#ifndef ADC_INTERFACE_H_
#define ADC_INTERFACE_H_

/*
 1-DEVSION_2
 2-DEVSION_4
 3-DEVSION_8
 4-DEVSION_16
 5-DEVSION_32
 6-DEVSION_64
 7-DEVSION_128
 

*/

#define DEVSION_2      1 
#define DEVSION_4      2 
#define DEVSION_8      3 
#define DEVSION_16     4 
#define DEVSION_32     5
#define DEVSION_64     6  
#define DEVSION_128    7 

#define  PRESCALER   DEVSION_8   

void ADC_Vid_Init(void) ; 

u16 ADC_u16_Read( u8 copy_u8_ch) ;


#endif /* ADC_INTERFACE_H_ */