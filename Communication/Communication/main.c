/*
 * Communication.c
 *
 * Created: 20-09-2019 04:00:07 PM
 * Author : hp
 
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "IoT.h"

int main(void)
{
	uartInit();
	DDRC=0b00000000;
	PORTC=0b11111111;
    /* Replace with your application code */
    adcInit();
	int arr[10];
	while (1) 
    {
		
		if(PINC & (1<<PINC7))		//for digital values
		{
			//PORTB = 0b00000000;
			putStr("1");
		}
		else
		{
			//PORTB = 0b01000000;
			putStr("0");
		}
		_delay_ms(500);
		/*int val=adcRead(0);		//for analog values
		itoa(val,arr,10);
		putStr(arr);*/
		_delay_ms(100);
		putStr("\n");
    }
}

