#include "../../LIB/STD_TYPE.h"
#include "../../MCAL/ADC/ADC_interface.h"
#include "LM35.h"

void LM35_voidInit()
{
	ADC_Vid_Init();
}

int LM35_u16GetTemp(u8 copy_u8Channel)
{
	u16 val = ADC_u16_Read(copy_u8Channel);
	int temp = val * 0.48828125; 
	return temp;
}
