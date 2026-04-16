#ifndef HAL_LM35_LM35_H_
#define HAL_LM35_LM35_H_

#define MAX_MILLI_VOLTAGE (u16)5000
#define MAX_ANALOG_VALUE  (u16)1024

void LM35_voidInit(void);
int  LM35_u16GetTemp(u8 copy_u8Channel);

#endif 