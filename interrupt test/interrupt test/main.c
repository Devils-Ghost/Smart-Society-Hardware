/*
 * interrrupt_design.c
 *
 * Created: 23-10-2019 05:43:17 PM
 * Author : hp
 */ 

/*input output upload use
  pinc7 pinb5 field6 garbage
  pinc6 pinb7 field1 street light
  pinc5 pinb1 field4 moisture 
  pind2 pinb6 field2 fire
  pind3 pinb4 field3 flood
  pinb2 pinb3 field5 burglary*/
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>	//INT0(PIND2): fire sensor, INT1(PIND3): water level, INT2(PINB2): burglar entry
#include <util/delay.h>
#include "uart.h"
#include "adc.h"

void ldr_check()		//Street light(PINC6,PINB7,field 1)	
{
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PINC6) & PINC)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field1=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB |= (1<<PINB7);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field1=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB &= ~(1<<PINB7);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
}
void garbage_check()	//Garbage(PINC7,PINB5,field 6)
{
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PINC7) & PINC)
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
void moisture_check()	//Moisture(PINC5,PINB1,field 4)
{
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PINC5) & PINC)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field4=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB |= (1<<PINB1);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field4=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB &= ~(1<<PINB1);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
}
int main(void)
{
	DDRA = 0b11111111;		//buzzer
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
	uart_string("AT+CWJAP=\"DDT\",\"Random no@20\"\r\n");
	_delay_ms(5000);
	//PORTB=0b00000100;
	_delay_ms(2000);
	
	//interrupt setup
	//PORTB = 0b11111111;
	_delay_ms(1000);
	//PORTB = 0b00000100;		//pull up on B2 switched on
	GICR |= (1<<INT0);
	GICR |= (1<<INT1);
	GICR |= (1<<INT2);
	MCUCR = 0x0E;	//rising edge of water level, fire sensor respectively 
					/*MCUCR bit 4-0: INT1,INT1,INT0,INT0
					  00-> low level trigger
					  01-> trigger on both edges
					  10-> trigger on falling edge
					  11-> trigger on rising edge*/
	MCUCSR= 0x00;	//for INT2(only edge triggered) MCUCSR bit 6
					/*0-> falling edge trigger
					  1-> rising edge trigger*/
	sei();			//interrupt enable
	
    /* Replace with your application code */
    while (1) 
    {	//unit test begin
		/*int arr[10];
		int val=adcRead(0);		//for analog values
		itoa(val,arr,10);
		putStr(arr);
		_delay_ms(100);*/
		//unit test end
		
		//main start
		ldr_check();
		if(PIND & (1<<PIND2)) 
		{
			PORTB |= 1<<PINB0;
			uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
			_delay_ms(2000);
			uart_string("AT+CIPSEND=51\r\n");
			_delay_ms(100);
			//data send
			uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field2=");
			uart_char('1');			//test values send 1 as 1 or "1"
			uart_string("\r\n");
			PORTB &= ~(1<<PINB6);
			_delay_ms(100);
			uart_string("AT+CIPCLOSE\r\n");
			_delay_ms(15000);
			PORTB &= ~(1<<PINB0);
			_delay_ms(1000);
		}	//check if interrupt values back to normal
		garbage_check();
		if(~(PIND & (1<<PIND3)))
		{
			PORTB |= 1<<PINB0;
			uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
			_delay_ms(2000);
			uart_string("AT+CIPSEND=51\r\n");
			_delay_ms(100);
			//data send
			uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field3=");
			uart_char('0');			//test values send 1 as 1 or "1"
			uart_string("\r\n");
			PORTB &= ~(1<<PINB4);
			_delay_ms(100);
			uart_string("AT+CIPCLOSE\r\n");
			_delay_ms(15000);
			PORTB &= ~(1<<PINB0);
			_delay_ms(1000);
		}	//check if interrupt values back to normal PIN D3
		moisture_check();
		if(PINB & (1<<PINB2))
		{
			PORTB |= 1<<PINB0;
			uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
			_delay_ms(2000);
			uart_string("AT+CIPSEND=51\r\n");
			_delay_ms(100);
			//data send
			uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field5=");
			uart_char('1');			//test values send 1 as 1 or "1"
			uart_string("\r\n");
			PORTB &= ~(1<<PINB3);
			_delay_ms(100);
			uart_string("AT+CIPCLOSE\r\n");
			_delay_ms(15000);
			PORTB &= ~(1<<PINB0);
			_delay_ms(1000);
		}	//check if interrupt values back to normal B2
    }
}//main end
ISR(INT0_vect)			//fire routine(PIND2,PINB6,field 2)
{
	//PORTA |= (1<<PINA7);	//buzzer on
	PORTB &= ~(1<<PINB0);
	_delay_ms(15000);
	//IoT module
	uart_string("\rAT+CIPCLOSE\r\n");
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PIND2) & PIND)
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
ISR(INT1_vect)			//water level routine(PIND3,PINB4,field 3)
{
	PORTB &= ~(1<<PINB0);
	_delay_ms(15000);
	//IoT module
	uart_string("\rAT+CIPCLOSE\r\n");
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	if((1<<PIND3) & PIND)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field3=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB |= (1<<PINB4);
	}
	else
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field3=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB &= ~(1<<PINB4);
	}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
	//IOT module
}
ISR(INT2_vect)			//house entry routine(PINB2,PINB3,field 5)
{
	PORTB &= ~(1<<PINB0);
	_delay_ms(15000);
	//IOT module
	uart_string("\rAT+CIPCLOSE\r\n");
	PORTB |= 1<<PINB0;
	uart_string("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",80\r\n");
	_delay_ms(2000);
	uart_string("AT+CIPSEND=51\r\n");
	_delay_ms(100);
	//data send
	/*if((1<<PINB2) & PINB)
	{
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field5=");
		uart_char('1');			//test values send 1 as 1 or "1"
		uart_string("\r\n");
		PORTB &= ~(1<<PINB3);
	}
	else
	{*/
		uart_string("GET /update?api_key=0TGZ9LBUZMJOHBXT&field5=");
		uart_char('0');			//test values
		uart_string("\r\n");
		PORTB |= (1<<PINB3);
	//}
	_delay_ms(100);
	uart_string("AT+CIPCLOSE\r\n");
	_delay_ms(15000);
	PORTB &= ~(1<<PINB0);
	_delay_ms(1000);
	//IOT module
}