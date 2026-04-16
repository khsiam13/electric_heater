/*
 * WDT_interface.h
 *
 * Created: 07/10/2023 16:13:28
 *  Author: AMIT
 */ 


#ifndef WDT_INTERFACE_H_
#define WDT_INTERFACE_H_

/*Typical Time-out  at VCC = 5.0V */

#define time_16_3ms          0x00
#define time_32_5ms          0x01
#define time_65ms            0x02
#define time_0_13s           0x03
#define time_0_26s           0x04
#define time_0_52s           0x05
#define time_1_0s            0x06
#define time_2_1s            0x07


void WDT_Vid_Enable(u8 copy_u8_time) ; 

void WDT_Vid_Disable(void) ; 


#endif /* WDT_INTERFACE_H_ */