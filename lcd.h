#ifndef LCD_H
#define LCD_H

void commandEnable(void);
void dataEnable(void);
void out_command(char);
void out_data(char);
void init_lcd(void);
void sendString(char*);
void clear_lcd(void);

#endif