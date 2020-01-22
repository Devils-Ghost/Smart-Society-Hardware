/*
 * project 1.c
 *
 * Created: 21-09-2019 03:49:56 PM
 * Author : hp
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "adc.h"
#include "uart.h"

void ldr_check()
{
	unsigned char digital;
	digital=getdata(0);
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field1=");
	uart_num(digital);
	uart_string("\r\n");
	if(digital<100)
	{
		PORTB |= 1<<PINB7;
	}
	else
	{
		PORTB &= ~(1<<PINB7);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
}
void fire_check()
{
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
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
}
void garbage_check()
{
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	if((1<<PINC6) & PINC)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field6=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB &= ~(1<<PINB5);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field6=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB |= (1<<PINB5);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
}
int main(void)
{
	/* Replace with your application code */
	//DDRA=(1<<PINA6);
	DDRB=0b11111111;
	DDRC=0b00000000;
	PORTC=0b11111111;
	PORTB=0b11111111;
	uart_init();
	adc_init();
	uart_string("AT+RST\r\n");
	_delay_ms(5000);
	uart_string("ATE0\r\n");
	uart_string("AT+CWMODE=3\r\n");
	_delay_ms(100);
	uart_string("AT+CWJAP=\"DDT\",\"abcd1234\"\r\n");
	_delay_ms(5000);
	PORTB=0b00000000;
	_delay_ms(2000);
    while (1) 
    {
		//ldr_check();
		fire_check();
		//garbage_check();
    }
}

