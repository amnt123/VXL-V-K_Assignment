#include "software_timer.h"
#include "scheduler.h"

static uint32_t deadline;
static bool armed, expired;

/* Valid for deadlines less than 2^31 ticks away, including across 32-bit wrap. */
bool tick_reached(uint32_t now, uint32_t target) {
    return (now - target) < UINT32_C(0x80000000);
}
void timer_start(uint32_t ticks) {
    deadline = SCH_Now() + ticks;
    armed = true;
    expired = (ticks == 0);
}
void timer_cancel(void) { armed = expired = false; }
void timer_update(void) {
    if (armed && tick_reached(SCH_Now(), deadline)) expired = true;
}
bool timer_expired(void) { return armed && expired; }
uint32_t timer_left(void) {
    uint32_t now = SCH_Now();
    return !armed || tick_reached(now, deadline) ? 0 : deadline - now;
}
