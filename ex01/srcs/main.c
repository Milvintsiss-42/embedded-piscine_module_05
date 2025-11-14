// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet.
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

#include "common_01.h"

volatile uint8_t	RV1_v = 0;
volatile uint8_t	LDR_v = 0;
volatile uint8_t	NTC_v = 0;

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

void	set_ADC_channel(uint8_t adc_channel)
{
	// Set ADC channel (doc Table 24-4.)
	ADMUX &= 0b11110000;
	ADMUX |= adc_channel;
}

uint8_t	get_ADC_conversion(uint8_t adc_channel)
{
	set_ADC_channel(adc_channel);
	start_new_ADC_conversion();
	wait_ADC_conversion_end();
	return ADCH;
}

int	main(void)
{
	ADCSRA |= BV(ADEN); // Enable ADC (doc section 24.9.2)
	ADMUX |= BV(ADLAR); // Left adjust ADCH and ADCL (doc section 24.9.1)

	// Use AVcc as voltage reference (doc Table 24-3.)
	ADMUX &= ~BV(REFS1);
	ADMUX |= BV(REFS0);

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
		RV1_v = get_ADC_conversion(ADC_CHANNEL_RV1);
		LDR_v = get_ADC_conversion(ADC_CHANNEL_LDR);
		NTC_v = get_ADC_conversion(ADC_CHANNEL_NTC);
	}
}

// Interrupt service routine that runs every 20ms
INTERRUPT(TIMER1_COMPA_vect_num)
{
	uart_printhex(RV1_v, 2);
	uart_printstr(", ");
	uart_printhex(LDR_v, 2);
	uart_printstr(", ");
	uart_printhex(NTC_v, 2);
	uart_printstr("\n\r");
}
