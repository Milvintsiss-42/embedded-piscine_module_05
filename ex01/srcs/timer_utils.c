#include "common_01.h"

// Init timer to trigger an interrupt every 20ms
void	timer1_init()
{
	// Disable global interrupts and save state of SREG (doc section 7.3.1)
	s_cli()

	// Set mode of timer1 to CTC (Clear Timer on Compare Match)
	// (waveform mode table: doc Table 16-4.)
	// (TCCR1A: doc section 16.11.1)
	// (TCCR1B: doc section 16.11.2)
	TCCR1A &= ~((0b1 << WGM10) | (0b1 << WGM11));
	TCCR1B |= (0b1 << WGM12);
	TCCR1B &= ~(0b1 << WGM13);

	// Set divider of timer1 to 256, so timer run at 16MHz / 256 = 62,5KHz
	// (doc Table 16-5.)
	TCCR1B &= ~((0b1 << CS10) | (0b1 << CS11));
	TCCR1B |= (0b1 << CS12);
	// Set TOP value of timer1 to 1250 "ticks", so every 20ms
	// (1 / 62,5KHz = 16 microseconds and 16us * 1250 = 20ms)
	// (doc 16.2.1)
	OCR1A = 1250;

	// Add an interrupt each time value of timer1 equals value in OCR1A
	// (doc section 16.11.8)
	TIMSK1 |= BV(OCIE1A);

	TCNT1 = 0; // Set timer1 to 0 (doc section 16.11.4)

	// Re-enable global interrupts if they where previously enabled
	s_sei()
}
