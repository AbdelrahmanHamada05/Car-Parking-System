/******************************************************************************
 *
 * Module: Ultrasonic Sensor
 *
 * File Name: ultrasonic.c
 *
 * Description: HC-SR04 driver using Timer1 Input Capture
 *
 * Author: Abdelrahman Hamada
 *
 ******************************************************************************/
#include "ultrasonic.h"
#include "icu.h"
#include "gpio.h"
#include <util/delay.h>
#include <util/atomic.h>
#include <avr/io.h>

static volatile uint16 g_echoTicks = 0;
static volatile uint8 g_captureState = 0;
static volatile uint8 g_captureReady = 0;

/*
 * Initialize Timer1 Input Capture for a 2 MHz counter clock
 * (16 MHz CPU / 8) and configure the HC-SR04 trigger output.
 */
void Ultrasonic_init(void)
{
    ICU_ConfigType config = {F_CPU_8, RISING};

    g_echoTicks = 0;
    g_captureState = 0;
    g_captureReady = 0;

    ICU_init(&config);
    ICU_setCallBack(Ultrasonic_edgeProcessing);

    GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT_ID,
                           ULTRASONIC_TRIGGER_PIN_ID,
                           PIN_OUTPUT);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,
                  ULTRASONIC_TRIGGER_PIN_ID,
                  LOGIC_LOW);
}

/* Send the 10 us trigger pulse required by the HC-SR04. */
void Ultrasonic_Trigger(void)
{
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,
                  ULTRASONIC_TRIGGER_PIN_ID,
                  LOGIC_HIGH);
    _delay_us(10);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID,
                  ULTRASONIC_TRIGGER_PIN_ID,
                  LOGIC_LOW);
}

/*
 * Trigger one measurement and wait for the echo window.
 * Returns ULTRASONIC_INVALID_DISTANCE when no complete pulse is captured.
 */
uint16 Ultrasonic_readDistance(void)
{
    uint16 echoTicks;
    uint8 captureReady;

    /*
     * Clear previous measurement state atomically. Clear ICF1 so a pending
     * capture from the previous trigger cannot be mistaken for this echo.
     */
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        g_echoTicks = 0;
        g_captureState = 0;
        g_captureReady = 0;

        ICU_setEdgeDetectionType(RISING);
        ICU_clearTimerValue();
        TIFR = (1 << ICF1);
    }

    Ultrasonic_Trigger();

    /* A 30 ms window covers the HC-SR04's nominal maximum-range echo pulse. */
    _delay_ms(30);

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        captureReady = g_captureReady;
        echoTicks = g_echoTicks;
    }

    if (!captureReady)
    {
        return ULTRASONIC_INVALID_DISTANCE;
    }

    /*
     * Timer1 ticks at 2 MHz: 2 ticks/us.
     * HC-SR04 distance in cm is approximately echo_us / 58.2.
     * Round to the nearest centimetre using integer arithmetic:
     * distance_cm = (echo_ticks * 10 / 1164).
     */
    return (uint16)((((uint32)echoTicks * 10UL) + 582UL) / 1164UL);
}

/* Capture the rising edge, then the falling edge of the echo pulse. */
void Ultrasonic_edgeProcessing(void)
{
    if (g_captureState == 0)
    {
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(FALLING);
        g_captureState = 1;
    }
    else
    {
        g_echoTicks = ICU_getInputCaptureValue();
        g_captureReady = 1;

        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(RISING);
        g_captureState = 0;
    }
}
