#include "lcd.h"
#include "board.h"
#include "board_config.h"
#include "scheduler.h"
#include "software_timer.h"
#include <string.h>

enum { COLS = 16, BACKLIGHT = 8, ENABLE = 4, RS = 1 };
static char wanted[2][COLS], shown[2][COLS];
static uint8_t init_step;
static uint32_t due;
/* First four values are raw nibbles, remaining values are full instructions. */
static const uint8_t init_sequence[] = {3, 3, 3, 2, 0x28, 0x08, 0x01, 0x06, 0x0c};

static unsigned nibble(uint8_t *out, uint8_t value, uint8_t rs) {
    uint8_t low = (uint8_t)((value << 4) | BACKLIGHT | rs);
    out[0] = low; out[1] = low | ENABLE; out[2] = low;
    return 3;
}
static unsigned byte(uint8_t *out, uint8_t value, uint8_t rs) {
    nibble(out, value >> 4, rs);
    nibble(out + 3, value & 15, rs);
    return 6;
}
void lcd_init(void) {
    memset(wanted, ' ', sizeof wanted);
    memset(shown, 0, sizeof shown);
    init_step = 0;
    due = SCH_Now() + 6;
}
void lcd_set_lines(const char *top, const char *bottom) {
    const char *lines[2] = {top, bottom};
    for (unsigned row = 0; row < 2; ++row) {
        const char *s = lines[row];
        for (unsigned col = 0; col < COLS; ++col)
            wanted[row][col] = *s ? *s++ : ' ';
    }
}
static bool send(const uint8_t *data, unsigned length) {
    if (board_i2c_write(LCD_ADDRESS_7BIT, data, length)) return true;
    init_step = 0;
    memset(shown, 0, sizeof shown);
    due = SCH_Now() + 100;
    return false;
}
void lcd_service(void) {
    if (!tick_reached(SCH_Now(), due)) return;
    uint8_t bytes[18];
    if (init_step < sizeof init_sequence) {
        uint8_t value = init_sequence[init_step];
        unsigned n = init_step < 4 ? nibble(bytes, value, 0) : byte(bytes, value, 0);
        if (send(bytes, n)) {
            ++init_step;
            due = SCH_Now() + 1;
        }
        return;
    }
    for (unsigned row = 0; row < 2; ++row) {
        for (unsigned col = 0; col < COLS; ++col) {
            if (wanted[row][col] == shown[row][col]) continue;
            unsigned n = byte(bytes, (uint8_t)(0x80u + row * 0x40u + col), 0);
            unsigned chars = col + 1 < COLS && shown[row][col + 1] != wanted[row][col + 1] ? 2 : 1;
            for (unsigned i = 0; i < chars; ++i)
                n += byte(bytes + n, (uint8_t)wanted[row][col+i], RS);
            if (send(bytes, n)) memcpy(&shown[row][col], &wanted[row][col], chars);
            return;
        }
    }
}
