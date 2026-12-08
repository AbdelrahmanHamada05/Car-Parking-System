/******************************************************************************
 *
 * Module: Ultrasonic Sensor
 *
 * File Name: ultrasonic.h
 *
 * Description: Header file for the HC-SR04 driver
 *
 * Author: Abdelrahman Hamada
 *
 ******************************************************************************/
#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "std_types.h"
#include "gpio.h"

#define ULTRASONIC_TRIGGER_PORT_ID   PORTD_ID
#define ULTRASONIC_TRIGGER_PIN_ID    PIN7_ID

/* Returned when no complete rising/falling echo pulse was captured. */
#define ULTRASONIC_INVALID_DISTANCE  0xFFFFU

void Ultrasonic_init(void);
void Ultrasonic_Trigger(void);

/*
 * Trigger one HC-SR04 measurement and return the rounded distance in cm.
 * Returns ULTRASONIC_INVALID_DISTANCE if the echo is not captured.
 */
uint16 Ultrasonic_readDistance(void);

void Ultrasonic_edgeProcessing(void);

#endif /* ULTRASONIC_H_ */
