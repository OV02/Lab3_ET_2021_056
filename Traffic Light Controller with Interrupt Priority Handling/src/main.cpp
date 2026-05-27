#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

volatile uint8_t emergency = 0;
volatile uint8_t pedestrian = 0;
volatile uint8_t maintenance = 0;

ISR(INT0_vect)
{
    emergency = 1;
}

ISR(INT1_vect)
{
    pedestrian = 1;
}

ISR(PCINT2_vect)
{
    maintenance = 1;
}

int main(void)
{
    DDRC = 0x1F;

    DDRD &= ~((1 << PD2) | (1 << PD3) | (1 << PD4));
    PORTD |= (1 << PD2) | (1 << PD3) | (1 << PD4);

    EICRA |= (1 << ISC01) | (1 << ISC11);

    EIMSK |= (1 << INT0) | (1 << INT1);

    PCICR |= (1 << PCIE2);
    PCMSK2 |= (1 << PCINT20);

    sei();

    while (1)
    {
        if (emergency)
        {
            PORTC = (1 << PC2) | (1 << PC3);
            _delay_ms(10000);
            emergency = 0;
        }

        else if (pedestrian)
        {
            PORTC |= (1 << PC1);
            _delay_ms(5000);

            PORTC = (1 << PC0) | (1 << PC4);
            _delay_ms(10000);

            pedestrian = 0;
        }

        else if (maintenance)
        {
            while (maintenance)
            {
                PORTC = (1 << PC1);
                _delay_ms(500);

                PORTC = 0;
                _delay_ms(500);

                if (!(PIND & (1 << PD4)))
                {
                    _delay_ms(200);

                    if (!(PIND & (1 << PD4)))
                    {
                        maintenance = 0;
                    }
                }
            }
        }

        else
        {
            PORTC = (1 << PC0) | (1 << PC4);
            _delay_ms(5000);

            PORTC = (1 << PC2) | (1 << PC3);
            _delay_ms(5000);
        }
    }
}