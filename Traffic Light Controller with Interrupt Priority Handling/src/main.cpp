#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

volatile uint8_t emergencyFlag = 0;
volatile uint8_t pedestrianFlag = 0;
volatile uint8_t maintenanceModeFlag = 0;

void allOFF()
{
    PORTB &= ~(1 << PB0);
    PORTB &= ~(1 << PB1);
    PORTB &= ~(1 << PB2);
    PORTB &= ~(1 << PB3);
    PORTB &= ~(1 << PB4);
}

void roadGreenMode()
{
    PORTB |= (1 << PB2);
    PORTB &= ~(1 << PB0);
    PORTB &= ~(1 << PB1);
    PORTB |= (1 << PB3);
    PORTB &= ~(1 << PB4);
}

void roadRedMode()
{
    PORTB |= (1 << PB0);
    PORTB &= ~(1 << PB2);
    PORTB &= ~(1 << PB1);
    PORTB |= (1 << PB4);
    PORTB &= ~(1 << PB3);
}

void emergencyMode()
{
    allOFF();

    PORTB |= (1 << PB2);
    PORTB |= (1 << PB3);

    for (int i = 0; i < 100; i++)
    {
        _delay_ms(100);
    }

    emergencyFlag = 0;
}

void pedestrianMode()
{
    PORTB |= (1 << PB1);

    for (int i = 0; i < 50; i++)
    {
        _delay_ms(100);
    }

    PORTB |= (1 << PB0);
    PORTB &= ~(1 << PB2);
    PORTB &= ~(1 << PB1);
    PORTB |= (1 << PB4);
    PORTB &= ~(1 << PB3);

    for (int i = 0; i < 100; i++)
    {
        _delay_ms(100);
    }

    pedestrianFlag = 0;
}

void maintenanceMode()
{
    while (maintenanceModeFlag)
    {
        allOFF();

        PORTB |= (1 << PB1);

        _delay_ms(500);

        PORTB &= ~(1 << PB1);

        _delay_ms(500);
    }
}

ISR(INT0_vect)
{
    emergencyFlag = 1;
}

ISR(INT1_vect)
{
    pedestrianFlag = 1;
}

ISR(PCINT2_vect)
{
    if (!(PIND & (1 << PD4)))
    {
        _delay_ms(50);

        if (!(PIND & (1 << PD4)))
        {
            maintenanceModeFlag ^= 1;

            while (!(PIND & (1 << PD4)));
        }
    }
}

int main(void)
{
    DDRB |= (1 << PB0);
    DDRB |= (1 << PB1);
    DDRB |= (1 << PB2);
    DDRB |= (1 << PB3);
    DDRB |= (1 << PB4);

    DDRD &= ~(1 << PD2);
    DDRD &= ~(1 << PD3);
    DDRD &= ~(1 << PD4);

    PORTD |= (1 << PD2);
    PORTD |= (1 << PD3);
    PORTD |= (1 << PD4);

    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);

    EICRA |= (1 << ISC11);
    EICRA &= ~(1 << ISC10);

    EIMSK |= (1 << INT0);
    EIMSK |= (1 << INT1);

    PCICR |= (1 << PCIE2);

    PCMSK2 |= (1 << PCINT20);

    sei();

    while (1)
    {
        if (maintenanceModeFlag)
        {
            maintenanceMode();
        }

        else if (emergencyFlag)
        {
            emergencyMode();
        }

        else if (pedestrianFlag)
        {
            pedestrianMode();
        }

        else
        {
            roadGreenMode();

            for (int i = 0; i < 50; i++)
            {
                _delay_ms(100);

                if (maintenanceModeFlag || emergencyFlag || pedestrianFlag)
                    break;
            }

            roadRedMode();

            for (int i = 0; i < 50; i++)
            {
                _delay_ms(100);

                if (maintenanceModeFlag || emergencyFlag || pedestrianFlag)
                    break;
            }
        }
    }
}