#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"

void init_config(void)
{
    TRISD = 0x00;
    PORTD = 0x00; 
    
    TRISA &= 0xF0;
    PORTA &= 0xF0;
    TRISB = 0x00;
    PORTB = 0x00;
    init_adc();
    init_digital_keypad();
}
int main()
{
    init_config();
    while(1)
    {
        get_rpm();
        process_indicator();
    }
}
