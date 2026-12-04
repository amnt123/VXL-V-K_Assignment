#include "fsm_manual.h"
#include "app.h"
#include "button.h"
#include "software_timer.h"

void fsm_manual_run(void) {
    uint8_t keys = button_take();
    if (keys & B_MODE) {
        app_enter(TUNING);
        return;
    }
    if (keys & B_USER) controller.environment_page = !controller.environment_page;
    if (!(keys & B_NEXT)) return;
    Phase p = controller.phase;
    bool guarded = (p == ALL_RED || p == R1_AMBER || p == R2_AMBER);
    if (guarded && !timer_expired()) return;
    phase_set(traffic_next(p));
    if (controller.phase == R1_AMBER || controller.phase == R2_AMBER)
        timer_start(phase_ticks(controller.phase));
    else
        timer_cancel();
}
