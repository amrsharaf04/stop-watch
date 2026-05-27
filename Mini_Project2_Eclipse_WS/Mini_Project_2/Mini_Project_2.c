#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

/* Global variables used for seconds, minutes and hours */
unsigned char sec1 = 0;
unsigned char sec2 = 0;
unsigned char min1 = 0;
unsigned char min2 = 0;
unsigned char hour1 = 0;
unsigned char hour2 = 0;

ISR(TIMER1_COMPA_vect)
{
	/* Increment the time each 1 second */
	sec1++;

	if(sec1 == 10)
	{
		sec1 = 0;
		sec2++;
	}

	if(sec2 == 6)
	{
		sec2 = 0;
		min1++;
	}

	if(min1 == 10)
	{
		min1 = 0;
		min2++;
	}

	if(min2 == 6)
	{
		min2 = 0;
		hour1++;
	}

	if(hour1 == 10)
	{
		hour1 = 0;
		hour2++;
	}

	/* Reset the Stop Watch if all the 7-segments are full */
	if(hour2 == 6)
	{
		sec1 = 0;
		sec2 = 0;
		min1 = 0;
		min2 = 0;
		hour1 = 0;
		hour2 = 0;
	}
}

ISR(INT0_vect)
{
	// Reset the stop watch by inserting zero to all variables of the stop watch
	sec1 = 0;
	sec2 = 0;
	min1 = 0;
	min2 = 0;
	hour1 = 0;
	hour2 = 0;
}

ISR(INT1_vect)
{
	// Pause the stop watch by stopping the clock (No clock source)
	TCCR1B &= (~(1<<CS10)) & (~(1<<CS11)) & (~(1<<CS12));
}

ISR(INT2_vect)
{
	// Resume the stop watch by returning the clock source applied to Timer1
	TCCR1B |= (1<<CS10) | (1<<CS12);
}

void Timer1_CTC_Init(void)
{
	/* Configure timer control register TCCR1A
	 * 1. Disconnect OC1A and OC1B  COM1A1=0 COM1A0=0 COM1B0=0 COM1B1=0
	 * 2. FOC1A=1 FOC1B=0 , because we are in case of non-pwm mode
	 * 3. CTC Mode WGM10=0 WGM11=0 (Mode Number 4)
	 */
	TCCR1A = (1<<FOC1A);

	/* Configure timer control register TCCR1B
	 * 1. CTC Mode WGM12=1 WGM13=0 (Mode Number 4)
	 * 2. Prescaler = F_CPU/1024 CS10=1 CS11=0 CS12=1
	 */
	TCCR1B = (1<<WGM12) | (1<<CS10) | (1<<CS12);

	/* Set timer1 initial count to zero */
	TCNT1 = 0;

	/* Set the Compare value to 1000 */
	OCR1A = 1000;

	/* Enable Timer1 Compare A Interrupt */
	TIMSK |= (1<<OCIE1A);
}

void INT0_Init(void)
{
	// Configure PD2 as input pin
	DDRD &= ~(1<<PD2);

	// Apply internal pull up resistor
	PORTD |= (1<<PD2);

	// Trigger INT0 with falling edge
	MCUCR |= (1<<ISC01);

	// Enable external interrupt pin INT0 (Module Interrupt Enable)
	GICR |= (1<<INT0);
}

void INT1_Init(void)
{
	// Configure PD3 as input pin
	DDRD &= ~(1<<PD3);

	// Trigger INT1 with rising edge
	MCUCR |= (1<<ISC10) | (1<<ISC11);

	// Enable external interrupt pin INT1 (Module Interrupt Enable)
	GICR |= (1<<INT1);
}

void INT2_Init(void)
{
	// Configure PB2 as input pin
	DDRB &= ~(1<<PB2);

	// Apply internal pull up resistor
	PORTB |= (1<<PB2);

	// Trigger INT2 with falling edge
	MCUCSR &= ~(1<<ISC2);

	// Enable external interrupt pin INT2 (Module Interrupt Enable)
	GICR |= (1<<INT2);
}

int main(void)
{
	/* Configure PC0, PC1, PC2 & PC3 as outputs */
	DDRC |= 0x0F;

	/* Clear PC0, PC1, PC2 & PC3 */
	PORTC &= 0xF0;

	/* Configure PA0, PA1, PA2, PA3, PA4 & PA5 as outputs */
	DDRA |= 0x3F;

	/* Clear the first 6 pins in PORTA */
	PORTA &= 0xC0;

	/* Enable Global Interrupt Enable bit (I-bit) */
	SREG |= (1<<7);

	Timer1_CTC_Init();
	INT0_Init();
	INT1_Init();
	INT2_Init();

	while(1)
	{

		// Enable the first 7-segment only
		PORTA &= 0xC0;
		PORTA |= (1<<PA0);

		// Insert the first digit in seconds to PORTC
		PORTC = (PORTC & 0xF0) | (sec1 & 0x0F);

		_delay_ms(2);

		// Enable the second 7-segment only
		PORTA &= 0xC0;
		PORTA |= (1<<PA1);

		// Insert the second digit in seconds to PORTC
		PORTC = (PORTC & 0xF0) | (sec2 & 0x0F);

		_delay_ms(2);

		// Enable the third 7-segment only
		PORTA &= 0xC0;
		PORTA |= (1<<PA2);

		// Insert the first digit in minutes to PORTC
		PORTC = (PORTC & 0xF0) | (min1 & 0x0F);

		_delay_ms(2);

		// Enable the fourth 7-segment only
		PORTA &= 0xC0;
		PORTA |= (1<<PA3);

		// Insert the second digit in minutes to PORTC
		PORTC = (PORTC & 0xF0) | (min2 & 0x0F);

		_delay_ms(2);

		// Enable the fifth 7-segment only
		PORTA &= 0xC0;
		PORTA |= (1<<PA4);

		// Insert the first digit in hours to PORTC
		PORTC = (PORTC & 0xF0) | (hour1 & 0x0F);

		_delay_ms(2);

		// Enable the sixth 7-segment only
		PORTA &= 0xC0;
		PORTA |= (1<<PA5);

		// Insert the second digit in hours to PORTC
		PORTC = (PORTC & 0xF0) | (hour2 & 0x0F);

		_delay_ms(2);
	}
}
