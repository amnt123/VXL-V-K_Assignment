#include "app.h"
#include "board.h"
#include "button.h"
#include "dht20.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "lcd.h"
#include "scheduler.h"
#include "software_timer.h"
#include "ui.h"

static uint32_t mode_task;
static const TaskFn run_mode[] = {fsm_automatic_run, fsm_manual_run, fsm_tuning_run};

static void sample_inputs(void) {
    button_sample();
    timer_update();
}
static void boot_light_off(void) { board_led(0, false); }

void app_enter(Mode mode) {
    if (mode_task != 0) SCH_Delete_Task(mode_task);
    button_clear();
    timer_cancel();
    controller.mode = mode;
    controller.environment_page = false;
    controller.invalid_edit = false;
    phase_set(ALL_RED);
    if (mode == TUNING) {
        controller.draft = controller.active;
        controller.field = EDIT_RED;
    } else {
        timer_start(phase_ticks(ALL_RED));
    }
    mode_task = SCH_Add_Task(run_mode[mode], 1, 1);
    if (mode_task == 0) controller.fault = true;
    ui_render();
}

bool app_start(void) {
    global_init();
    phase_set(ALL_RED);
    button_init();
    timer_cancel();
    dht20_init();
    lcd_init();
    mode_task = 0;
    board_led(0, true);
    if (!SCH_Add_Task(sample_inputs, 1, 1) ||
        !SCH_Add_Task(dht20_service, 2, 2) ||
        !SCH_Add_Task(lcd_service, 1, 1) ||
        !SCH_Add_Task(ui_render, 10, 10) ||
        !SCH_Add_Task(boot_light_off, 300, 0)) {
        controller.fault = true;
        return false;
    }
    app_enter(AUTOMATIC);
    return !controller.fault;
}
