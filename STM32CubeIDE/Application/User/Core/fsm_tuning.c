#include "fsm_tuning.h"
#include "app.h"
#include "button.h"

static void adjust(uint8_t *value, uint8_t low, uint8_t high, uint8_t key) {
    if (key == B_PLUS && *value < high) ++*value;
    if (key == B_MINUS && *value > low) --*value;
}
void fsm_tuning_run(void) {
    uint8_t keys = button_take();
    if (keys & B_MODE) {
        if (durations_valid(controller.draft)) {
            controller.active = controller.draft;
            app_enter(AUTOMATIC);
        } else {
            controller.invalid_edit = true;
        }
        return;
    }
    if (keys & B_USER) {
        app_enter(AUTOMATIC);
        return;
    }
    if (keys & B_NEXT) {
        controller.field = (Field)((controller.field + 1) % 3);
        controller.invalid_edit = false;
        return;
    }
    uint8_t edit = keys & (B_PLUS | B_MINUS);
    if (edit != B_PLUS && edit != B_MINUS) return;
    controller.invalid_edit = false;
    switch (controller.field) {
    case EDIT_RED:   adjust(&controller.draft.red, 2, 70, edit); break;
    case EDIT_GREEN: adjust(&controller.draft.green, 1, 60, edit); break;
    case EDIT_AMBER: adjust(&controller.draft.amber, 1, 10, edit); break;
    }
}
