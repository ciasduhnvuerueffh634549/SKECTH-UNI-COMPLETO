/**
 * @file 		Config.h 
 * @brief   Configuration file for embedded system  

 */

#include "Config.h"

#ifdef USE_LCD

/////////////////////////////////////////////
/**
 * @brief Inizializzo LCD
 */

 bool LCD_Init(int NumRows, int NumCols)
 {
    lcd.init();
    lcd.backlight();

    return true;
 }
 /////////////////////////////////////////////

 /////////////////////////////////////////////
/**
 * @brief scrivo messaggio su LCD
 */

void LCD_Write(int row, int col, const char * message)
{
    LCD_SetCursor(row, col);
    lcd.print( message);
}

void LCD_Clear()
{
    lcd.clear();
}
void LCD_SetCursor(int row, int col)
{
    lcd.setCursor(col, row);
}

/////////////////////////////////////////////
/**
 * @brief diagnosticaLCD
 */
void LCD_Test()
{
    LCD_Clear();
    LCD_Write(0, 0, "LCD ACTIVE");
}

 #endif//USE_LCD