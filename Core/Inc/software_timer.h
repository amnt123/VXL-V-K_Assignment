#ifndef CO3009_SOFTWARE_TIMER_H
#define CO3009_SOFTWARE_TIMER_H

#include <stdbool.h>
#include <stdint.h>

bool tick_reached(uint32_t now, uint32_t target);
void timer_start(uint32_t ticks);
void timer_cancel(void);
void timer_update(void);
bool timer_expired(void);
uint32_t timer_left(void);

#endif
