/*
 * EEPROM_interface.h
 *
 * Created: 27/10/2023 15:52:20
 *  Author: AMIT
 */ 


#ifndef EEPROM_INTERFACE_H_
#define EEPROM_INTERFACE_H_

void EEPROM_Vid_Send_Data(u16 copy_u16_address, u8 copy_u8data) ; 
u8 EEPROM_u8_Recive_Data(u16 copy_u16_address) ; 



#endif /* EEPROM_INTERFACE_H_ */