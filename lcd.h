/*
 * lcd.h
 *
 * Created: 9/15/2025 10:26:32 PM
 *  Author: vklad
 */ 

#ifndef LCD_H_
#define LCD_H_

#include "avr/io.h"

/* User defined settings */
#define LCD_DATA_PORT PORTD
#define LCD_DATA_DDR  DDRD
#define LCD_DATA_PIN  PIND 
#define LCD_COM_PORT  PORTC
#define LCD_COM_DDR   DDRC

#define LCD_RS 0
#define LCD_RW 1
#define LCD_E 2

#define LCD_D4 7
#define LCD_D5 6
#define LCD_D6 5
#define LCD_D7 4
	
/* End of user defined settings */

#define DDRAM_ADDR0 0x00
#define DDRAM_ADDR1 0x40
#define DDRAM_ADDR2 0x10
#define DDRAM_ADDR3 0x50

#define BUSY_FLAG   _BV(7)

#define CMD_SET_ADDR _BV(7)

#define COMPORT_OUTPUT    LCD_COM_DDR |= ((1 << LCD_RS) | (1 << LCD_E) | (1 << LCD_RW))
#define DATAPORT_OUTPUT   LCD_DATA_DDR |= ((1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7)) 
#define DATAPORT_INPUT    LCD_DATA_DDR &= ~((1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7))
 
typedef enum {
  Command = 0,
  Data = 1
} LCDSend_TypeDef;
#define set_data_type(expr) \
	((expr) ? (LCD_COM_PORT |= (1 << LCD_RS)) : \
	(LCD_COM_PORT &= ~(1 << LCD_RS)))
 
typedef enum {
  LCD_Mode_4bit = 0x0,
  LCD_Mode_8bit = 0x1
} LCDMode_TypeDef;
#define IS_LCD_MODE(MODE) (((MODE) == LCD_Mode_4bit) || ((MODE) == LCD_Mode_8bit))

typedef enum {
  LCD_Display_off = 0x0,
  LCD_Display_on = 0x1
} LCDDisplay_TypeDef;
#define IS_LCD_DISPLAY(DISPLAY) (((DISPLAY) == LCD_Display_off) || ((DISPLAY) == LCD_Display_on))

typedef enum {
  LCD_Cursor_off = 0x0,
  LCD_Cursor_off_blinking = 0x1,
  LCD_Cursor_on_noblinking = 0x2,
  LCD_Cursor_on_blinking = 0x3
} LCDCursor_TypeDef;
#define IS_LCD_CURSOR(CURSOR) (((CURSOR) == LCD_Cursor_off) || ((CURSOR) == LCD_Cursor_off_blinking) || \
                               ((CURSOR) == LCD_Cursor_on_noblinking) || ((CURSOR) == LCD_Cursor_on_blinking))

typedef enum {
  LCD_Lines_1 = 0x0,
  LCD_Lines_2 = 0x1
} LCDLines_TypeDef;
#define IS_LCD_LINES(LINES) (((LINES) == LCD_Lines_1) || ((LINES) == LCD_Lines_2))

typedef enum {
  LCD_Font_5x8 = 0x0,
  LCD_Font_5x11 = 0x1
} LCDFont_TypeDef;
#define IS_LCD_FONT(FONT) (((FONT) == LCD_Font_5x8) || ((FONT) == LCD_Font_5x11))

typedef enum {
  LCD_Entry_AddrIncrement_NoShiftDisplay = 0x2,
  LCD_Entry_AddrDecrement_NoShiftDisplay = 0x0,
  LCD_Entry_AddrIncrement_ShiftDisplay = 0x3,
  LCD_Entry_AddrDecrement_ShiftDisplay = 0x4
} LCDEntryMode_TypeDef;
#define IS_LCD_ENTRY_MODE(MODE) (((MODE) == LCD_Entry_AddrIncrement_NoShiftDisplay) || \
                                 ((MODE) == LCD_Entry_AddrDecrement_NoShiftDisplay) || \
                                 ((MODE) == LCD_Entry_AddrIncrement_ShiftDisplay) || \
                                 ((MODE) == LCD_Entry_AddrDecrement_ShiftDisplay))

typedef struct {
  LCDMode_TypeDef LCD_Mode;
  LCDLines_TypeDef LCD_Lines;
  LCDFont_TypeDef LCD_Font;
  LCDDisplay_TypeDef LCD_Display;
  LCDCursor_TypeDef LCD_Cursor;
  LCDEntryMode_TypeDef LCD_EntryMode;
} LCD_InitTypeDef;

/* LCD command */
#define LCD_CLEAR() (lcd_send_byte(0x01, Command))
#define LCD_RETURN_HOME() (lcd_send_byte(0x02, Command))
#define LCD_SET_ADDR(ADDR) (lcd_send_byte((1 << 7) | (ADDR), Command))

void lcd_send_byte(char data, LCDSend_TypeDef);
void lcd_read_byte(char*, LCDSend_TypeDef);
void lcd_init(LCD_InitTypeDef*);
void lcd_out(char*);
void lcd_in(char*, unsigned char);
void lcd_write_custom_char(unsigned char, unsigned char*);
void lcd_set_ddram_addr(uint8_t addr);
void lcd_put_string(uint8_t row, uint8_t col, const char *s);

#endif /* LCD_H_ */