// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet.
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

#include "common_04.h"

// Leds D1(PB0), D2(PB1), D3(PB2), D4(PB4)
#define LEDS_MASK	(BV(PB0) | BV(PB1) | BV(PB2) | BV(PB4))

int	main(void)
{
	uint8_t	ADCH_ret = 0;

	DDRB |= LEDS_MASK; // Set leds as output

	init_ADC();
	init_rgb();
	while (1)
	{
		ADCH_ret = ADCH;

		wheel(ADCH_ret);

		PORTB &= ~LEDS_MASK;
		if (ADCH_ret > (25 * 255 / 100))
			PORTB |= BV(PB0);
		if (ADCH_ret > (50 * 255 / 100))
			PORTB |= BV(PB1);
		if (ADCH_ret > (75 * 255 / 100))
			PORTB |= BV(PB2);
		if (ADCH_ret == 255)
			PORTB |= BV(PB4);
	}
}
