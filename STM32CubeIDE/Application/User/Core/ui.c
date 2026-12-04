#include "ui.h"
#include "global.h"
#include "dht20.h"
#include "lcd.h"
#include "software_timer.h"
#include <stdio.h>

void ui_render(void) {
    char top[32], bottom[40];
    if (controller.fault) {
        lcd_set_lines("Scheduler fault", "R1:R R2:R");
        return;
    }
    if (controller.mode == TUNING) {
        static const char *const names[] = {"RED", "GREEN", "AMBER"};
        Durations d = controller.draft;
        unsigned values[] = {d.red, d.green, d.amber};
        snprintf(top, sizeof top, "SET %s %us", names[controller.field], values[controller.field]);
        if (controller.invalid_edit) snprintf(bottom, sizeof bottom, "Need R=G+A (%u)", (unsigned)(d.green+d.amber));
        else snprintf(bottom, sizeof bottom, "R%u G%u A%u", (unsigned)d.red, (unsigned)d.green, (unsigned)d.amber);
    } else {
        char a, b;
        traffic_symbols(controller.phase, &a, &b);
        snprintf(top, sizeof top, "%s R1:%c R2:%c", controller.mode == AUTOMATIC ? "AUTO" : "MAN", a, b);
        if (controller.environment_page) {
            Reading r = dht20_latest();
            if (!r.valid) snprintf(bottom, sizeof bottom, "Sensor offline");
            else {
                unsigned magnitude = (unsigned)(r.temperature10 < 0 ? -r.temperature10 : r.temperature10);
                snprintf(bottom, sizeof bottom, "%s%u.%uC %u.%u%%", r.temperature10 < 0 ? "-" : "",
                         magnitude/10, magnitude%10, (unsigned)r.humidity10/10, (unsigned)r.humidity10%10);
            }
        } else {
            unsigned left = (unsigned)((timer_left() + 99) / 100);
            if (controller.mode == AUTOMATIC) snprintf(bottom, sizeof bottom, "Phase left %us", left);
            else if (left) snprintf(bottom, sizeof bottom, "Hold %us", left);
            else snprintf(bottom, sizeof bottom, "B2: next phase");
        }
    }
    lcd_set_lines(top, bottom);
}
