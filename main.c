#include "lcd.h"
#include "pwm.h"

void main(void)
{
    long res;
    init_lcd();
    init_adc();
    init_messages();
    init_pwm1();
    init_pwm2();
    init_motor();
    while(1)
    {
        res = analogRead();
        setDutyCycle(res);
        sendDutyCycle();
    }
}