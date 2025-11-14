#pragma once

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#ifndef UART_BAUDRATE
# define UART_BAUDRATE 115200
#endif

// Returns a byte with `bit` set.
#define BV(bit) (0b1 << (bit))

// Equivalent to ISR
// ISR = Interrupt service routine
// We use r_INTERRUPT to expand N if N is also a macro.
#define INTERRUPT(N) r_INTERRUPT(N)
#define r_INTERRUPT(N) \
	void __vector_ ## N (void) \
		__attribute__ ((__signal__, __used__, __externally_visible__)); \
	void __vector_ ## N (void)

// Save SREG and disable global interrupts.
// Use `s_sei()` to restore previous state.
// Unused variable flag can be issued by compiler if you don't use `s_sei()`
// or `sSREG` later.
#define s_cli() \
	char sSREG = SREG; \
	cli();

// Restore SREG to previous state saved by s_cli(), if interrupts were enabled
// before calling `s_cli()`, they will be restored.
// `s_cli()` must be called before using this macro.
#define s_sei() \
	if (sSREG & BV(SREG_I)) \
		sei();

// Integer division with rounding to nearest integer.
// This can overflow if numerator + denominator / 2 > ULONG_MAX.
// This doesn't work either for negative numbers.
#define INT_R_DIV(numerator, denominator) \
	(((numerator) + ((denominator) / 2)) / (denominator))


// Channel R on PD5 (OC0B/T1)
#define LRED	BV(PD5)
// Channel G on PD6 (OC0A/AIN0)
#define LGREEN	BV(PD6)
// Channel B on PD3 (OC2B/INT1)
#define LBLUE	BV(PD3)
#define LRGB	(LRED | LGREEN | LBLUE)

#define SW1	0
#define SW2	1

#define ADC_CHANNEL_RV1		(0b0000)
#define ADC_CHANNEL_LDR		(0b0001)
#define ADC_CHANNEL_NTC		(0b0010)
// Internal Temperature Sensor
#define ADC_CHANNEL_ITS		(0b1000)

void	timer1_init();

void	uart_init(void);
void	uart_tx(unsigned char c);
char	uart_rx(void);
void	uart_printstr(char *str);
void	uart_printhex(uint16_t value, uint8_t min_length);
void	uart_printnumber(uint16_t value, uint8_t min_length);
void 	input(
	char *hint,
	char *buffer,
	uint8_t is_password,
	uint16_t min_length,
	uint16_t max_length,
	char *authorized_charset);
