/*
 * LCD_interface.h
 *
 * Created: 01/09/2023 17:28:08
 *  Author: AMIT
 */ 


#ifndef LCD_INTERFACE_H_
#define LCD_INTERFACE_H_


#define  LCD_MODE     FOUR_BIT

 
#define  EIGHT_BIT     0 
#define  FOUR_BIT      1 


/*****************************************************************************
* Function Name: LCD_Vid_Send_Data
* Purpose      : Send data  to lcd
* Parameters   : copy_u8_data
* Return value : void
*****************************************************************************/
void LCD_Vid_Send_Data(u8 copy_u8_data) ;
/*****************************************************************************
* Function Name: LCD_Vid_Send_Command
* Purpose      : Send command to lcd
* Parameters   : copy_u8_command
* Return value : void
*****************************************************************************/
void LCD_Vid_Send_Command(u8 copy_u8_command) ;
/*****************************************************************************
* Function Name: LCD_Vid_Init
* Purpose      : initialized LCD  
* Parameters   : void 
* Return value : void
*****************************************************************************/
void LCD_Vid_Init(void) ;

void LCD_Send_String(u8 *copy_u8_char) ;


void  LCD_Vid_GOTOXY(u8 copy_u8_x , u8 copy_u8_y) ; 


void LCD_Vid_draw_data( u8 copy_u8_pattern , u8 * copy_u8_data,u8 copy_u8_x , u8 copy_u8_y) ;

void LCD_Vid_Send_number(u32 data) ;

#endif /* LCD_INTERFACE_H_ */