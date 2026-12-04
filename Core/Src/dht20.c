#include "dht20.h"
#include "board.h"
#include "scheduler.h"
#include "software_timer.h"

typedef enum { CHECK_STATUS, RESTORE_SELECT, RESTORE_READ, RESTORE_WRITE,
               TRIGGER, FETCH } Stage;
static Stage stage;
static uint32_t due, triggered;
static unsigned reg_index;
static bool restored;
static uint8_t saved[3];
static Reading reading;
static const uint8_t registers[] = {0x1b, 0x1c, 0x1e};

static uint8_t crc8(const uint8_t *data, unsigned count) {
    uint8_t crc = 0xff;
    for (unsigned i = 0; i < count; ++i) {
        crc ^= data[i];
        for (unsigned bit = 0; bit < 8; ++bit)
            crc = (uint8_t)((crc & 0x80) ? (crc << 1) ^ 0x31 : crc << 1);
    }
    return crc;
}
bool dht20_decode(const uint8_t f[7], Reading *result) {
    if ((f[0] & 0x80) || crc8(f, 6) != f[6]) return false;
    uint32_t h = ((uint32_t)f[1] << 12) | ((uint32_t)f[2] << 4) | (f[3] >> 4);
    uint32_t t = ((uint32_t)(f[3] & 15u) << 16) | ((uint32_t)f[4] << 8) | f[5];
    result->humidity10 = (uint16_t)((h * 1000u + (1u << 19)) >> 20);
    result->temperature10 = (int16_t)((int32_t)((t * 2000u + (1u << 19)) >> 20) - 500);
    result->valid = true;
    return true;
}
Reading dht20_latest(void) { return reading; }

static void later(Stage next, uint32_t wait) {
    stage = next;
    due = SCH_Now() + wait;
}
static void fail(void) {
    reading.valid = false;
    board_led(1, false);
    restored = false;
    later(CHECK_STATUS, 200);
}
void dht20_init(void) {
    reading = (Reading){0};
    restored = false;
    reg_index = 0;
    board_led(1, false);
    later(CHECK_STATUS, 10); /* At least 100 ms after power-on. */
}
void dht20_service(void) {
    uint32_t now = SCH_Now();
    if (!tick_reached(now, due)) return;
    uint8_t data[7];
    switch (stage) {
    case CHECK_STATUS:
        /* A master read of address 0x38 puts 0x71 on the bus. */
        if (!board_i2c_read(DHT20_ADDRESS, data, 1)) { fail(); return; }
        if (data[0] & 0x80) { fail(); return; }
        if ((data[0] & 0x18) == 0x18) { later(TRIGGER, 1); return; }
        if (restored) { fail(); return; }
        reg_index = 0;
        later(RESTORE_SELECT, 1);
        return;
    case RESTORE_SELECT:
        data[0] = registers[reg_index]; data[1] = data[2] = 0;
        if (!board_i2c_write(DHT20_ADDRESS, data, 3)) { fail(); return; }
        later(RESTORE_READ, 1);
        return;
    case RESTORE_READ:
        if (!board_i2c_read(DHT20_ADDRESS, saved, 3)) { fail(); return; }
        later(RESTORE_WRITE, 1);
        return;
    case RESTORE_WRITE:
        data[0] = (uint8_t)(0xb0 | registers[reg_index]);
        data[1] = saved[1]; data[2] = saved[2];
        if (!board_i2c_write(DHT20_ADDRESS, data, 3)) { fail(); return; }
        if (++reg_index == sizeof registers) {
            restored = true;
            later(CHECK_STATUS, 2);
        } else later(RESTORE_SELECT, 1);
        return;
    case TRIGGER: {
        static const uint8_t cmd[] = {0xac, 0x33, 0x00};
        if (!board_i2c_write(DHT20_ADDRESS, cmd, sizeof cmd)) { fail(); return; }
        triggered = now;
        later(FETCH, 8);
        return;
    }
    case FETCH:
        if (!board_i2c_read(DHT20_ADDRESS, data, sizeof data)) { fail(); return; }
        if ((data[0] & 0x80) && now - triggered < 20u) { later(FETCH, 2); return; }
        if (!dht20_decode(data, &reading)) { fail(); return; }
        board_led(1, true);
        stage = TRIGGER;
        due = triggered + 200; /* 2 s trigger-to-trigger. */
        return;
    }
}
