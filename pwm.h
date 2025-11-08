#ifndef PWM_H
#define PWM_H

void init_pwm1(void);
void init_pwm2(void);
void init_motor(void);
void setDutyCycle(long);
void sendDutyCycle(void);
void init_adc(void);
void init_messages(void);
long analogRead(void);

#endif