#include "fsm_automatic.h"
#include "app.h"
#include "button.h"
#include "software_timer.h"

void fsm_automatic_run(void) {
    uint8_t keys = button_take();
    if (keys & B_MODE) {
        app_enter(MANUAL);
        return;
    }
    if (keys & B_USER) controller.environment_page = !controller.environment_page;
    if (timer_expired()) {
        phase_set(traffic_next(controller.phase));
        timer_start(phase_ticks(controller.phase));
    }
}
