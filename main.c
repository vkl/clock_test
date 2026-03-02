/*
 * clock_test.c
 *
 * Created: 9/15/2025 6:36:21 PM
 * Author : vklad
 */
#define F_CPU 16000000UL

#include <stdio.h>
#include <avr/io.h>
#include <avr/common.h>
#include <util/delay.h>

#include "lcd.h"
#include "usart.h"

static volatile char counter;
static char buf[6];
static uint8_t val0;
static uint8_t val1;

static void hc165_spi_init(void);
static void timer1_init(void);
static void hc165_read_spi(void);

#define HC165_PL_PORT PORTB
#define HC165_PL_DDR  DDRB
#define HC165_PL_PIN  1

int
main(void)
{
	LCD_InitTypeDef lcd_cfg = {
		.LCD_Cursor = LCD_Cursor_off,
		.LCD_Display = LCD_Display_on,
		.LCD_Lines = LCD_Lines_2,
		.LCD_Mode = LCD_Mode_4bit,
		.LCD_Font = LCD_Font_5x11,
		.LCD_EntryMode = LCD_Entry_AddrIncrement_NoShiftDisplay		
	};

	lcd_init(&lcd_cfg);
	timer1_init();
	USART_Init();
	hc165_spi_init();
	sei();
	
    while (1) {
		;
    }
}

static void
timer1_init(void)
{
	// Set CTC mode (Clear Timer on Compare Match)
	TCCR1B |= (1 << WGM12);

	//OCR1A = 15624;
	OCR1A = 1562;

	// Enable Output Compare A Match Interrupt
	TIMSK1 |= (1 << OCIE1A);

	// Start timer with prescaler 1024
	TCCR1B |= (1 << CS12) | (1 << CS10);
}

static void
hc165_spi_init(void) {
	// Configure PL as output
	HC165_PL_DDR |= (1 << HC165_PL_PIN);
	HC165_PL_PORT |= (1 << HC165_PL_PIN); // idle HIGH (shift mode)

	// Configure SPI: SCK (PB5), MOSI (PB3), SS (PB2) as outputs, MISO (PB4) as input
	DDRB |= (1 << PINB5) | (1 << PINB3) | (1 << PINB2);
	DDRB &= ~(1 << PINB4); // MISO input

	// Enable SPI, Master, clock fosc/16 (adjust SPR0/SPR1 for speed)
	SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0) | (1 << DORD); // | (1 << SPIE);
}

static void
hc165_read_spi(void) {
	// Load parallel inputs into shift register
	HC165_PL_PORT &= ~(1 << HC165_PL_PIN); // PL = 0
	_delay_us(1);
	HC165_PL_PORT |= (1 << HC165_PL_PIN);  // PL = 1 (now shiftable)
	_delay_us(1);

	// Clock out 8 bits via SPI: write dummy 0xFF to generate 8 SCK edges and read SPDR
	SPDR = 0xFF;
	while (!(SPSR & (1 << SPIF)));
	val0 = SPDR;
	
	SPDR = 0xFF;
	while (!(SPSR & (1 << SPIF)));
	val1 = SPDR;

	sprintf(buf, "%X%X:%X%X", ((val0 >> 4) & 0xF),
			(val0 & 0xF), ((val1 >> 4) & 0xF),
			(val1 & 0xF));
	lcd_put_string(0, 0, buf);
	USART_SendStr(buf);
}

/* Interrupts */

ISR(TIMER1_COMPA_vect)
{
	hc165_read_spi();
}

