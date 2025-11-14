#include "common_04.h"

static void	enable_red_led(int8_t value)
{
	// Shut down OC0B (PD5/Red led) on Compare Match and light it up at
	//  Bottom.
	// (doc Table 15-6.)
	OCR0B = value; // Set duty cycle of the red led.
	TCCR0A &= ~BV(COM0B0);
	TCCR0A |= BV(COM0B1);
}

static void	disable_red_led()
{
	// Disable Compare Match on OC0B (PD5/Red led)
	// (doc Table 15-6.)
	TCCR0A &= ~(BV(COM0B0) | BV(COM0B1));
	// Set duty cycle to minimum.
	// (useless here but it will prevent led to be at max when compare match is
	//  re-enabled)
	OCR0B = 0;
}

static void	enable_green_led(int8_t value)
{
	// Shut down OC0A (PD6/Green led) on Compare Match and light it up at
	//  Bottom.
	// (doc Table 15-3.)
	OCR0A = value; // Set duty cycle of the green led.
	TCCR0A &= ~BV(COM0A0);
	TCCR0A |= BV(COM0A1);
}

static void	disable_green_led()
{
	// Disable Compare Match on OC0A (PD6/Green led)
	// (doc Table 15-3.)
	TCCR0A &= ~(BV(COM0A0) | BV(COM0A1));
	// Set duty cycle to minimum.
	// (useless here but it will prevent led to be at max when compare match is
	//  re-enabled)
	OCR0A = 0;
}

static void	enable_blue_led(int8_t value)
{
	// Shut down OC2B (PD3/Blue led) on Compare Match and light it up at
	//  Bottom.
	// (doc Table 18-3.)
	OCR2B = value; // Set duty cycle of the blue led.
	TCCR2A &= ~BV(COM2B0);
	TCCR2A |= BV(COM2B1);
}

static void	disable_blue_led()
{
	// Disable Compare Match on OC2B (PD3/Blue led)
	// (doc Table 18-3.)
	TCCR2A &= ~(BV(COM2B0) | BV(COM2B1));
	// Set duty cycle to minimum.
	// (useless here but it will prevent led to be at max when compare match is
	//  re-enabled)
	OCR2B = 0;
}

static void	init_timer0()
{
	// Set mode of timer0 to PWM 3 (Pulse Width Modulation)
	// (waveform mode table: doc Table 15-8.)
	// (TCCR0A: doc section 15.9.1)
	// (TCCR0B: doc section 15.9.2)
	TCCR0A |= BV(WGM00) | BV(WGM01);
	TCCR0B &= ~BV(WGM02);

	// Set divider of timer0 to 1, so timer run at F_CPU (16MHz)
	// (doc Table 15-9.)
	TCCR0B &= ~(BV(CS02) | BV(CS01));
	TCCR0B |= BV(CS00);

	disable_red_led();
	disable_green_led();
	// Set duty cycle of Green led to minimum.
	// Compare match is disabled so it wont do anything at the moment.
	// (doc section 15.9.4)
	OCR0A = 0;
	// Set duty cycle of Red led to minimum.
	// Compare match is disabled so it wont do anything at the moment.
	// (doc section 15.9.5)
	OCR0B = 0;
}

static void	init_timer2()
{
	// Set mode of timer2 to PWM 3 (Pulse Width Modulation)
	// (waveform mode table: doc Table 18-8.)
	// (TCCR2A: doc section 18.11.1)
	// (TCCR2B: doc section 18.11.2)
	TCCR2A |= BV(WGM20) | BV(WGM21);
	TCCR2B &= ~BV(WGM22);

	// Set divider of timer2 to 1, so timer run at F_CPU (16MHz)
	// (doc Table 18-9.)
	TCCR2B &= ~(BV(CS22) | BV(CS21));
	TCCR2B |= BV(CS20);

	disable_blue_led();

	// Set duty cycle of Blue led to minimum.
	// Compare match is disabled so it wont do anything at the moment.
	// (doc section 18.11.5)
	OCR2B = 0;
}

void	init_rgb()
{
	DDRD |= LRGB;

	s_cli()

	init_timer0();
	init_timer2();
	TCNT0 = 0; // Set timer0 to 0 // (doc section 15.9.3)
	TCNT2 = 0; // Set timer2 to 0 // (doc section 18.11.3)

	s_sei()
}

void	set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
	r != 0 ? enable_red_led(r) : disable_red_led();
	g != 0 ? enable_green_led(g) : disable_green_led();
	b != 0 ? enable_blue_led(b) : disable_blue_led();
}

void	wheel(uint8_t pos)
{
	pos = 255 - pos;
	if (pos < 85) {
		set_rgb(255 - pos * 3, 0, pos * 3);
	} else if (pos < 170) {
		pos = pos - 85;
		set_rgb(0, pos * 3, 255 - pos * 3);
	} else {
		pos = pos - 170;
		set_rgb(pos * 3, 255 - pos * 3, 0);
	}
}
