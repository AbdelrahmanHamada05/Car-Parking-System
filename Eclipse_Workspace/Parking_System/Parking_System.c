/*
 ======================================================================================
 Name        : Parking_System.c
 Author      : Abdelrahman Hamada
 Description : Car Parking System
 Date        : 26/9/2025
 ======================================================================================
 */
#include "hal.h"
#include <util/delay.h>
#include <avr/io.h>

int main(void)
{
    uint16 distance;

    /*------------ Initializations -------------*/
    LCD_init();
    Ultrasonic_init();
    LED_init();
    Buzzer_init();

    /* Enable global interrupts after the ICU callback and peripherals are ready. */
    SREG |= (1 << 7);

    LCD_displayStringRowColumn(0, 0, "Distance =      ");

    while (1)
    {
        /* Read a fresh ultrasonic measurement. */
        distance = Ultrasonic_readDistance();

        /*
         * Do not treat a missing echo as a clear parking space or reuse
         * the previous distance. Show a distinct sensor state instead.
         */
        if (distance == ULTRASONIC_INVALID_DISTANCE)
        {
            LCD_displayStringRowColumn(0, 0, "NO ECHO - SENSOR");
            LCD_displayStringRowColumn(1, 0, "CHECK SENSOR    ");

            Buzzer_on();
            LED_on(LED_RED);
            LED_off(LED_GREEN);
            LED_off(LED_BLUE);

            _delay_ms(100);
            continue;
        }

        /* Clear both LCD rows before writing shorter values/status strings. */
        LCD_displayStringRowColumn(0, 0, "Distance =      ");
        LCD_moveCursor(0, 10);
        LCD_intgerToString((int)distance);
        LCD_displayString("cm");
        LCD_displayStringRowColumn(1, 0, "                ");

        /*
         * Parking distance indication:
         * <= 5 cm: STOP, buzzer ON, all LEDs flash.
         * 6..10 cm: all LEDs ON, buzzer OFF.
         * 11..15 cm: red and green ON.
         * 16..20 cm: red ON only.
         * > 20 cm: all LEDs OFF, buzzer OFF.
         */
        if (distance <= 5)
        {
            LCD_displayStringRowColumn(1, 0, "STOP");
            Buzzer_on();

            LED_on(LED_RED);
            LED_on(LED_GREEN);
            LED_on(LED_BLUE);
            _delay_ms(200);

            LED_off(LED_RED);
            LED_off(LED_GREEN);
            LED_off(LED_BLUE);
            _delay_ms(200);
        }
        else if (distance <= 10)
        {
            Buzzer_off();

            LED_on(LED_RED);
            LED_on(LED_GREEN);
            LED_on(LED_BLUE);
        }
        else if (distance <= 15)
        {
            Buzzer_off();

            LED_on(LED_RED);
            LED_on(LED_GREEN);
            LED_off(LED_BLUE);
        }
        else if (distance <= 20)
        {
            Buzzer_off();

            LED_on(LED_RED);
            LED_off(LED_GREEN);
            LED_off(LED_BLUE);
        }
        else
        {
            Buzzer_off();

            LED_off(LED_RED);
            LED_off(LED_GREEN);
            LED_off(LED_BLUE);
        }
    }

    return 0;
}
