#ifndef CO3009_BUTTON_H
#define CO3009_BUTTON_H

#include <stdint.h>
enum { B_MODE = 1u, B_NEXT = 2u, B_PLUS = 4u, B_MINUS = 8u, B_USER = 16u };
void button_init(void);
void button_sample(void);
uint8_t button_take(void);
void button_clear(void);

#endif
