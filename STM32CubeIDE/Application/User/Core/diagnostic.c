#include "diagnostic.h"
#include "board.h"
#include "board_config.h"
#include "scheduler.h"

volatile BenchState bench;
static uint8_t address;
static bool lamp0, lamp1;
static void scan_one(void) {
    bench.raw_levels = board_raw_buttons();
    bench.pressed = board_buttons();
    if (bench.scan_done) return;
    if (board_i2c_probe(address) && bench.count < sizeof bench.acknowledged)
        bench.acknowledged[bench.count++] = address;
    if (++address > 0x77) bench.scan_done = true;
}
static void pattern(void) {
    uint8_t step = (uint8_t)((SCH_Now() / 200u) % 8u);
    bench.road = step < 4 ? 1 : 2;
    bench.raw_code = step & 3u;
    board_lamps(step < 4 ? bench.raw_code : TL1_OFF_CODE,
                step < 4 ? TL2_OFF_CODE : bench.raw_code);
}
static void toggle_pa5(void) { board_led(0, lamp0 = !lamp0); }
static void toggle_pc9(void) { board_led(1, lamp1 = !lamp1); }
bool diagnostic_start(void) {
    bench = (BenchState){0};
    address = 0x08;
    lamp0 = lamp1 = false;
    return SCH_Add_Task(scan_one, 1, 1) && SCH_Add_Task(pattern, 0, 200)
        && SCH_Add_Task(toggle_pa5, 0, 50) && SCH_Add_Task(toggle_pc9, 0, 100);
}
