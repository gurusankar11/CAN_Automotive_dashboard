#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "ssd.h"

uint16_t get_rpm()
{
    unsigned char ssd[4];
    unsigned short adc_reg_val;
    adc_reg_val = read_adc(CHANNEL4);
    adc_reg_val = adc_reg_val * 5.866; // range 0-1023 so to convert 6000 val * val/1024
    unsigned int temp = adc_reg_val;
    for (int j = 3; j >= 0; j--) {
        ssd[j] = digits[temp % 10]; // map digit to 7-segment encoding
        temp /= 10;
    }
    display(ssd);
}
void process_indicator()
{
    static unsigned int delay = 0;
    static int flag = 0;
    static unsigned char state = 0;
    unsigned char key;
    key = read_digital_keypad(STATE_CHANGE);
    switch (key) {
        case SWITCH1: flag = 1;
            break;
        case SWITCH2: flag = 2;
            break;
        case SWITCH3: flag = 3;
            break;
        case SWITCH4: flag = 4;
            break;
        default: break;
    }
    if (++delay >= 100) {
        delay = 0;
        state = !state;
    }
    switch (flag) {
        case 1: // Left indicator blink
            RB0 = state;
            RB1 = state;
            RB6 = 0;
            RB7 = 0;
            break;
        case 2: //  OFF indicator
            RB0 = 0;
            RB1 = 0;
            RB6 = 0;
            RB7 = 0;
            break;
        case 3: // Hazard (left & right indicator blink)
            RB0 = state;
            RB1 = state;
            RB6 = state;
            RB7 = state;
            break;
        case 4: // Right indicator blink
            RB0 = 0;
            RB1 = 0;
            RB6 = state;
            RB7 = state;
            break;
        default: // All OFF (if nothing selected yet)
            RB0 = RB1 = RB6 = RB7 = 0;
            break;
    }
}
void display(unsigned char *ssd) {
    for (int i = 0; i < 4; i++) {
        PORTD = ssd[i];
        PORTA = (PORTA & 0xF0) | (1 << i);
        for (unsigned int wait = 1000; wait--;);
    }
}