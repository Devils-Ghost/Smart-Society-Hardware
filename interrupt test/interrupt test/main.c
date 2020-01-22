/*
 * interrrupt_design.c
 *
 * Created: 23-10-2019 05:43:17 PM
 * Author : hp
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>	//INT0(PIND2): fire sensor, INT1(PIND3): water level, INT2(PINB2): not defined
#include <util/delay.h>
#include "IoT.h"

int main(void)
{
	uartInit();
	DDRB = 0b11111011;		//PINB2 interrupt input
	PORTB = 0b11111111;
	_delay_ms(1000);
	PORTB = 0b00000100;		//pull up on B2 switched on
	DDRD =0b00000000;
	PORTD =0b11111111;
	GICR |= (1<<INT0);
	GICR |= (1<<INT1);
	GICR |= (1<<INT2);
	MCUCR = 0x0E;	//rising edge of water level, fire sensor respectively 
					/*MCUCR bit 4-0: INT1,INT1,INT0,INT0
					  00-> low level trigger
					  01-> trigger on both edges
					  10-> trigger on falling edge
					  11-> trigger on rising edge*/
	MCUCSR= 0x40;	//for INT2(only edge triggered) MCUCSR bit 6
					/*0-> falling edge trigger
					  1-> rising edge trigger*/
	sei();			//interrupt enable
	DDRA |= 0b10000000;
	
    /* Replace with your application code */
    while (1) 
    {
		if(PIND & (1<<PIND2)) {PORTA &= ~(1<<PINA7); PORTB &= ~(1<<PINB7); }	//buzzer off
		//if(~(GICR && (1<<INT1))) {PORTB &= ~(1<<PINB4);}	//water pump off	
    }
}

ISR(INT0_vect)	
{
	PORTA |= (1<<PINA7);	//buzzer on
	PORTB |= (1<<PINB7);
	_delay_ms(5000);
	//IOT module
}
ISR(INT1_vect)
{
	PORTB |= (1<<PINB4);	//LED B4 for water pump
	//IOT module
}
ISR(INT2_vect)
{
	//IOT module
}
