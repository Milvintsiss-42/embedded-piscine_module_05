// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet.
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

#include "common_00.h"

int	main(void)
{
	ADCSRA |= BV(ADEN); // Enable ADC (doc section 24.9.2)
	ADMUX |= BV(ADLAR); // Left adjust ADCH and ADCL (doc section 24.9.1)

	// Use AVcc as voltage reference (doc Table 24-3.)
	ADMUX &= ~BV(REFS1);
	ADMUX |= BV(REFS0);

	// Set channel to ADC0(PC0/RV1) (doc Table 24-4.)
	// Those are default, but set for consistency.
	ADMUX &= ~(BV(MUX3) | BV(MUX2) | BV(MUX1) | BV(MUX0));

	// Set prescaler to 128 (doc Table 24-5.)
	// The ADC need a clock source between 50kHz and 200kHz, a prescaler of 128
	//  give a clock source of 16MHz / 128 = 125kHz.
	// (doc section 24.4)
	ADCSRA |= BV(ADPS2) | BV(ADPS1) | BV(ADPS0);

	// Disable power reduction of the ADC (doc section 10.11.3)
	PRR &= ~BV(PRADC);

	// Enable auto triggering (doc section 24.9.2)
	ADCSRA |= BV(ADATE);
	// Set trigger source to Free Running Mode.
	// This will start a new conversion as soon as ADCH is read (in left adjust
	//  mode). It will set ADSC to 1.
	// (doc Table 24-6. and section 24.9.2)
	ADCSRB &= ~(BV(ADTS2) | BV(ADTS1) | BV(ADTS0));

	// Start first conversion (doc section 24.9.2)
	ADCSRA |= BV(ADSC);

	uart_init();
	timer1_init();
	sei();
	while (1) {}
}

// Interrupt service routine that runs every 20ms
INTERRUPT(TIMER1_COMPA_vect_num)
{
	uart_printhex(ADCH, 2);
	uart_printstr("\n\r");
}
