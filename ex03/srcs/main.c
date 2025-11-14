// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet.
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

#include "common_03.h"

volatile double	ITS_rv = 0; // ITS real value after transformation

void	start_new_ADC_conversion()
{
	// (doc section 24.9.2)
	ADCSRA |= BV(ADSC);
}

void	wait_ADC_conversion_end()
{
	// (doc section 24.9.2)
	while (!(ADCSRA & BV(ADIF)))
		;
}

void	set_ADC_channel(uint16_t adc_channel)
{
	// Set ADC channel (doc Table 24-4.)
	ADMUX &= 0b11110000;
	ADMUX |= adc_channel;
}

uint16_t	get_ADC_conversion(uint16_t adc_channel)
{
	set_ADC_channel(adc_channel);
	start_new_ADC_conversion();
	wait_ADC_conversion_end();

	// Reading ADCH in 10bit mode flush the value in both registers, so we need
	//  to read ADCL before ADCH.
	uint8_t ADCL_ret = ADCL;
	return (ADCH << 8) + ADCL_ret;
}

int	main(void)
{
	uint16_t	ITS_v = 0;

	ADCSRA |= BV(ADEN); // Enable ADC (doc section 24.9.2)
	ADMUX &= ~BV(ADLAR); // Right adjust ADCH and ADCL (doc section 24.9.1)

	// Use Internal 1.1V as voltage reference (doc Table 24-3.)
	// As required to use ADC8 (in doc section 24.8).
	ADMUX |= BV(REFS0) | BV(REFS1);

	// Set prescaler to 128 (doc Table 24-5.)
	// The ADC need a clock source between 50kHz and 200kHz, a prescaler of 128
	//  give a clock source of 16MHz / 128 = 125kHz.
	// (doc section 24.4)
	ADCSRA |= BV(ADPS2) | BV(ADPS1) | BV(ADPS0);

	// Disable power reduction of the ADC (doc section 10.11.3)
	PRR &= ~BV(PRADC);

	uart_init();
	timer1_init();
	sei();
	while (1)
	{
		ITS_v = get_ADC_conversion(ADC_CHANNEL_ITS);

		// Using sample values from doc Table 24-2, we can create a linear
		//  equation resulting in : Celsius = mV * 0.91 - 260.74
		// However without using correct calibration values we cannot have a
		//  correct result. The two main available documentations for the MCU
		//  give different values, but both result in incorrect conversions.
		ITS_rv = (double)ITS_v * 0.91 - 260.74;
	}
}

// Interrupt service routine that runs every 20ms
INTERRUPT(TIMER1_COMPA_vect_num)
{
	if (ITS_rv < 0)
	{
		uart_printstr("Temperature not available\n\r");
		return ;
	}
	uart_printnumber(ITS_rv, 2);
	uart_printstr("\n\r");
}
