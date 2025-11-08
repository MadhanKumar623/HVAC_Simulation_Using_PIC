#include <xc.h>
#define _XTAL_FREQ 6000000

void clear_lcd()
{
    PORTD = 0x01&0xf0;
    RD0 = 0;
    RD1 = 1;
    __delay_ms(2);
    RD1 = 0;
    __delay_ms(2);
    PORTD = (0x01<<4)&0xf0;
    RD1 = 1;
    __delay_ms(2);
    RD1 = 0;
    __delay_ms(2);
}

void commandEnable()
{
    RD0 = 0;
    RD1 = 1;
    __delay_ms(1);
    RD1 = 0;
    __delay_ms(1);
}

void dataEnable()
{
    RD0 = 1;
    RD1 = 1;
    __delay_ms(1);
    RD1 = 0;
    __delay_ms(1);
}

void out_command(char a)
{
    PORTD = a&0xf0;
    commandEnable();
    PORTD = (a<<4)&0xf0;
    commandEnable();
}

void out_data(char a)
{
    PORTD = a&0xf0;
    dataEnable();
    PORTD = (a<<4)&0xf0;
    dataEnable();
}

void init_lcd()
{
    TRISD = 0x00;
    out_command(0x02);
    out_command(44); //for 4 bit interface
    out_command(12);
}

void sendString(char *ptr)
{
    while(*ptr != '\0')
    {
        out_data(*ptr);
        ptr++;
    }
}