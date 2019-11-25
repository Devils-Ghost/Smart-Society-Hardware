/*
 * interrrupt_design.c
 *
 * Created: 23-10-2019 05:43:17 PM
 * Author : hp
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>	//INT0: fire sensor, INT1: water level
#include <util/delay.h>
#include "IoT.h"

int main(void)
{
	uartInit();
	GICR |= (1<<INT0);
	GICR |= (1<<INT1);
	MCUCR = 0x0E;	//rising edge of water level, fire sensor respectively 
					/*MCUCR bit 4-0: INT1,INT1,INT0,INT0
					  00-> low level trigger
					  01-> trigger on both edges
					  10-> trigger on falling edge
					  11-> trigger on rising edge*/
	sei();
	DDRA |= 0b10000000;
	DDRB |=(1<<PINB4);
	DDRD |=(1<<PIND2);
    /* Replace with your application code */
    while (1) 
    {
		if((1<<PIND2) && PIND)
		{
			putStr("1");
		}
		else
		{
			putStr("0");
		}
		_delay_ms(100);
		putStr("\n");
		if(GICR && (1<<INT0)) {PORTA &= ~(1<<PINA7);}	//buzzer off
		if(~(GICR && (1<<INT1))) {PORTB &= ~(1<<PINB4);}	//water pump off	
    }
}

ISR(INT0_vect)	
{
	PORTA |= (1<<PINA7);	//buzzer on
	//IOT module
}
ISR(INT1_vect)
{
	PORTB |= (1<<PINB4);	//LED B4 for water pump
	//IOT module
}

