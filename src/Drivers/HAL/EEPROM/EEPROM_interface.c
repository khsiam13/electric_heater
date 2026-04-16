/*
 * EEPROM_interface.c
 *
 * Created: 27/10/2023 15:52:45
 *  Author: AMIT
 */ 
#include "../../LIB/BIT_MATH.h" 
#include "../../LIB/STD_TYPE.h" 
#include "../../MCAL/TWI/TWI_interface.h"
#include "EEPROM_interface.h"
#include <util/delay.h> 

#define  F_CPU 16000000UL 

void EEPROM_Vid_Send_Data(u16 copy_u16_address, u8 copy_u8data){
	
	u8 Loc_device_address=0b1010000|copy_u16_address>>8 ; 
	
	/* send start condition */
	TWI_Send_StartCondition()  ;
	  /* SEND the address packet */
	  TWI_Send_SlaveAddress_With_Write(Loc_device_address) ; 
	  /* send the lSB of the location address */
	  TWI_Master_Send_data((u8)copy_u16_address) ; 
	  /*   send the data  */
	  TWI_Master_Send_data(copy_u8data) ; 
	  /*  send stop condition*/
	  TWI_Send_StopCondition() ; 
	  _delay_ms(50) ; 
}
u8 EEPROM_u8_Recive_Data(u16 copy_u16_address) {
	
	u8 Loc_u8_val=0 ; 
	
	u8 Loc_device_address=0b1010000|copy_u16_address>>8 ;
	
	/* send start condition */
	TWI_Send_StartCondition()  ;
	/* SEND the address packet */
	TWI_Send_SlaveAddress_With_Write(Loc_device_address) ;
	/* send the lSB of the location address */
	TWI_Master_Send_data((u8)copy_u16_address) ;
	
	/* SEND repeated start  */
	TWI_Send_RepeatedStart() ; 
	/* send the address packet again*/
	  TWI_Send_SlaveAddress_With_Read(Loc_device_address) ; 
	
       /* master read data */
	    TWI_Master_Recive_data(&Loc_u8_val) ; 
	/*  send stop condition*/
	TWI_Send_StopCondition() ;
	
	
	return Loc_u8_val ; 
}