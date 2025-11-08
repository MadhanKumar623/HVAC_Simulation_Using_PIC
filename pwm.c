#include <xc.h>
#include <stdio.h>
#include "lcd.h"

#define _XTAL_FREQ 6000000

float temp, voltage, rpm;
long dutyCycle, d;
char str[20], a;
int percent;

void init_pwm1()
{
    TRISC = 0x00;
    T2CON = 0x06;
    CCP1CON = 0x0c;
    PR2 = 0xbb; //500 Hz frequency
}

void init_pwm2()
{
    TRISC = 0x00;
    T2CON = 0x06;
    CCP2CON = 0x0c;
    PR2 = 0xbb; //500 Hz frequency
}

void init_motor()
{
    TRISB = 0x00;
    PORTB = 0x05;
}

void setDutyCycle(long res)
{
    voltage = res * 0.0048828; //for 10 bit ADC resolution in 4.88mV
    temp = voltage / 0.01; //converted to celcius (10mV per deg celcius)
    sprintf(str, "%.1f", temp);
    out_command(0x8d);
    sendString(str);
    dutyCycle = temp * 675 / 150; //for 500 Hz 90% duty cycle value is 675
    d = dutyCycle * 80 / 100; //reduced duty cycle for cooling unit motor
    a = dutyCycle;
    a = (a & 0x03) << 4;
    CCP1CON |= a;
    CCPR1L = dutyCycle >> 2;
    a = d;
    a = (a & 0x03) << 4;
    CCP2CON |= a;
    CCPR2L = d >> 2;
}

void sendDutyCycle()
{
    percent = d * 100 / 675;
    sprintf(str, "%d", percent);
    out_command(0x9f);
    sendString(str);
    sendString(" % Duty");
    percent = dutyCycle * 100 / 675;
    sprintf(str, "%d", percent);
    out_command(0xdf);
    sendString(str);
    sendString(" % Duty");
}

void init_adc()
{
    TRISA = 0x01;
    ADCON0 = 0x81;
    ADCON1 = 0x8e;
}

void init_messages()
{
    out_command(0x84); sendString("WELCOME TO");
    out_command(0xc4); sendString("HVAC SYSTEM");
    out_command(0x99); sendString("PROTOTYPE");
    out_command(0xd4); sendString("SIMULATION - PROTEUS");
    __delay_ms(3000);
    clear_lcd();
    out_command(0x80); sendString("Temperature:");
    out_command(0x92); out_data(223); //for displaying degree symbol from CGRAM inside LCD display
    out_command(0x93); out_data('C');
    out_command(0xc3); sendString("<MOTOR STATUS>");
    out_command(0x94); sendString("Cool Motor: ");
    out_command(0xd4); sendString("Blow Motor: ");
}

long analogRead()
{
    long result;
    ADCON0 |= 0x04;
    while (ADCON0 & 0x04);
    result = (ADRESH << 8) + ADRESL;
    return result;
}