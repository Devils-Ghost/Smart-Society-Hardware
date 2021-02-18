/*
 * interrrupt_design.c
 *
 * Created: 23-10-2019 05:43:17 PM
 * Author : hp
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>	//INT0(PIND2): fire sensor, INT1(PIND3): water level, INT2(PINB2): burglar entry
#include <util/delay.h>
#include "uart.h"
#include "adc.h"

unsigned char get_ldr()   //pinc6 pinb7 field1
{
	unsigned char ret_val;
	PORTB |= 1<<PINB0;
	if((1<<PINC6) & PINC)
	{
		ret_val='1';
		PORTB |= (1<<PINB7);
	}
	else
	{
		ret_val='0';
		PORTB &= ~(1<<PINB7);
	}
	PORTB &= ~(1<<PINB0);
	return ret_val;
}
unsigned char get_fire() //pind2 pinb6 field2
{
	unsigned char ret_val='0';
	if(PIND & (1<<PIND2))
	{
		PORTB |= 1<<PINB0;
		ret_val='1';
		PORTB &= ~(1<<PINB6);
		PORTB &= ~(1<<PINB0);
	}	//check if interrupt values back to normal
	else {
		PORTB |= (1<<PINB6);
	}
	return ret_val;
}
unsigned char get_water_level() //pind3 pinb4 field3
{
	unsigned char ret_val='1';
	if(~(PIND & (1<<PIND3)))
	{
		PORTB |= 1<<PINB0;
		ret_val='0';
		PORTB &= ~(1<<PINB4);
		PORTB &= ~(1<<PINB0);
	}	
	else {
		PORTB |= (1<<PINB4);
	}
	return ret_val;
}
unsigned char get_moisture() //pinc5 pinb1 field4
{
	unsigned char ret_val;
	PORTB |= 1<<PINB0;
	if((1<<PINC5) & PINC)
	{
		ret_val='1';
		PORTB |= (1<<PINB1);
	}
	else
	{
		ret_val='0';
		PORTB &= ~(1<<PINB1);
	}
	PORTB &= ~(1<<PINB0);
	return ret_val;
}
unsigned char get_burglar() //pinb2 pinb3 field5
{
	unsigned char ret_val='0';
	if(PINB & (1<<PINB2))
	{
		PORTB |= 1<<PINB0;
		ret_val='1';
		PORTB &= ~(1<<PINB3);
		PORTB &= ~(1<<PINB0);
	}else {
		PORTB |= (1<<PINB3);
	}	
	return ret_val;
}
unsigned char get_garbage() //pinc7 binb5 field6
{
	unsigned char ret_val;
	if((1<<PINC7) & PINC)
	{
		ret_val='1';
		PORTB &= ~(1<<PINB5);
	}
	else
	{
		ret_val='0';
		PORTB |= (1<<PINB5);
	}
	PORTB &= ~(1<<PINB0);
	return ret_val;
}
int main(void)
{
	DDRA = 0b10000000;		//buzzer
	DDRB = 0b11111011;		/*B7-> for street lights
							  B6-> for fire
							  B5-> for garbage
							  B4-> for water level
							  B3-> for burglar entry
							  B2-> interrupt INT2 input
							  B1-> for garden water
							  B0-> IoT module in progress*/
	DDRC=0b00000000;		//inputs
	DDRD =0b00000000;		//interrupts
	PORTC=0b11111111;		//input pullup enable
	PORTD =0b11111111;		//input pullup enable
	
	//ESP setup
	//PORTB=0b11111111;
	uart_init();
	adc_init();
	uart_string("AT+RST\r\n");
	_delay_ms(5000);
	uart_string("ATE0\r\n");
	uart_string("AT+CWMODE=3\r\n");
	_delay_ms(100);
	uart_string("AT+CWJAP=\"DDT\",\"Rand no@20\"\r\n");
	_delay_ms(5000);
	//PORTB=0b00000100;
	_delay_ms(2000);
	
	//interrupt setup
	PORTB = 0b11111111;
	_delay_ms(1000);
	PORTB = 0b00000100;		//pull up on B2 switched on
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
	
    /* Replace with your application code */
    while (1) 
    {
		unsigned char ldr_val=get_ldr();
		unsigned char fire_val=get_fire();
		unsigned char water_level_val=get_water_level();
		unsigned char moisture_val=get_moisture();
		unsigned char burglar_val=get_burglar();
		unsigned char garbage_val=get_garbage();
		PORTB |= 1<<PINB0;
		uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
		_delay_ms(2000);
		uart_string("AT+CIPSEND=96\r\n");
		_delay_ms(100);
		//data send
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field1=");
		uart_char(ldr_val);
		uart_string("&field2=");
		uart_char(fire_val);
		uart_string("&field3=");
		uart_char(water_level_val);
		uart_string("&field4=");
		uart_char(moisture_val);
		uart_string("&field5=");
		uart_char(burglar_val);
		uart_string("&field6=");
		uart_char(garbage_val);
		uart_string("\r\n");
		_delay_ms(100);
		uart_string("AT+CIPCLOSE\r\n");
		_delay_ms(15000);
		PORTB &= ~(1<<PINB0);
    }
}
/*ISR(INT0_vect)			//fire routine(field 2,PINB6)
{
	PORTA |= (1<<PINA7);	//buzzer on
	
	//IoT module
	uart_string("\rAT+CIPCLOSE\r\n");
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PINC7) & PINC)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field2=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB &= ~(1<<PINB6);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field2=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB |= (1<<PINB6);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
	//IOT module
}
ISR(INT1_vect)			//water level routine(field 3,PINB4)
{
	//IoT module
	uart_string("\rAT+CIPCLOSE\r\n");
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PINC7) & PINC)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field3=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB &= ~(1<<PINB4);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field3=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB |= (1<<PINB4);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
	//IOT module
}*/
ISR(INT2_vect)			//house entry routine(field 5,PINB3)
{
	//IOT module
	uart_string("\rAT+CIPCLOSE\r\n");
	unsigned char ldr_val=get_ldr();
	unsigned char fire_val=get_fire();
	unsigned char water_level_val=get_water_level();
	unsigned char moisture_val=get_moisture();
	unsigned char burglar_val= '0';
	unsigned char garbage_val=get_garbage();
	PORTB |= 1<<PINB0;
	PORTB |= (1<<PINB3);
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=96\r\n");
	_delay_ms(100);
	//data send
	uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field1=");
	uart_char(ldr_val);
	uart_string("&field2=");
	uart_char(fire_val);
	uart_string("&field3=");
	uart_char(water_level_val);
	uart_string("&field4=");
	uart_char(moisture_val);
	uart_string("&field5=");
	uart_char(burglar_val);
	uart_string("&field6=");
	uart_char(garbage_val);
	uart_string("\r\n");
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	/*uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PINC7) & PINC)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field5=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB &= ~(1<<PINB3);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field5=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB |= (1<<PINB3);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);*/
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
	//IOT module
}