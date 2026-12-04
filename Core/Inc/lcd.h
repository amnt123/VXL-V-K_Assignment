#ifndef CO3009_LCD_H
#define CO3009_LCD_H

/* HD44780, 16 x 2, PCF8574: RS=P0, RW=P1, E=P2, BL=P3, data=P4..P7. */
void lcd_init(void);
void lcd_set_lines(const char *top, const char *bottom);
void lcd_service(void);

#endif
