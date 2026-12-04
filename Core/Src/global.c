#include "global.h"
#include "scheduler.h"

Controller controller;

void global_init(void) {
    controller = (Controller){.mode = AUTOMATIC, .phase = ALL_RED,
                              .active = {.red = 7, .green = 5, .amber = 2}};
}
void phase_set(Phase phase) {
    controller.phase = phase;
    traffic_apply(phase);
}
uint32_t phase_ticks(Phase phase) {
    if (phase == ALL_RED) return 1000u / TICK_MS;
    uint32_t seconds = (phase == R1_AMBER || phase == R2_AMBER)
                       ? controller.active.amber : controller.active.green;
    return seconds * (1000u / TICK_MS);
}
bool durations_valid(Durations d) {
    return d.green >= 1 && d.green <= 60 && d.amber >= 1 && d.amber <= 10
        && d.red >= 2 && d.red <= 70 && d.red == d.green + d.amber;
}
