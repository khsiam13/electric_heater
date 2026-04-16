#ifndef SSD_H
#define SSD_H

#define SSD_LIMIT   10

void SSD_voidInit          (u8 copy_u8Port);                     /* To initialize port connected to the display as output */
void SSD_voidDisplayDigit  (u8 copy_u8Port, u8 copy_u8Digit);    /* To display the digit on the display */

#endif