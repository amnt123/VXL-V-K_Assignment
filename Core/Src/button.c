#include "button.h"
#include "board.h"
#include "scheduler.h"
#include "software_timer.h"

static uint8_t stable, pending, suppressed, count[5];
static uint32_t repeat_at[5];

void button_init(void) {
    stable = pending = suppressed = 0;
    for (unsigned i = 0; i < 5; ++i) count[i] = 0;
}
void button_sample(void) {
    uint8_t raw = board_buttons();
    uint32_t now = SCH_Now();
    for (unsigned i = 0; i < 5; ++i) {
        uint8_t bit = (uint8_t)(1u << i);
        if (((raw ^ stable) & bit) == 0) count[i] = 0;
        else if (++count[i] == 3) {
            stable ^= bit;
            count[i] = 0;
            if (stable & bit) {
                pending |= bit;
                repeat_at[i] = now + 60;
            } else suppressed &= (uint8_t)~bit;
        }
        if ((bit & (B_PLUS | B_MINUS)) && (stable & raw & bit)
            && tick_reached(now, repeat_at[i])) {
            pending |= bit;
            repeat_at[i] = now + 20;
        }
    }
}
uint8_t button_take(void) {
    uint8_t result = pending & (uint8_t)~suppressed;
    pending = 0;
    return result;
}
void button_clear(void) { pending = 0; suppressed |= stable; }
