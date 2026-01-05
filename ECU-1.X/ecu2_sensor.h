/* 
 * File:   ecu1_sensor.h
 * Author: Emertxe
 *
 * Created on March 20, 2025, 6:14 PM
 */
#ifndef ECU1_SENSOR_H
#define	ECU1_SENSOR_H

#include <stdint.h>
#include "digital_keypad.h"
#include <xc.h>

#define SPEED_ADC_CHANNEL 0x04
#define INDI_LEFT        SWITCH1
#define INDI_OFF         SWITCH2
#define HAZARD           SWITCH3
#define INDI_RIGHT        SWITCH4


uint16_t get_rpm();
void process_indicator();

#endif		

