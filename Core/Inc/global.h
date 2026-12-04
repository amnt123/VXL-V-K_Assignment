#ifndef CO3009_GLOBAL_H
#define CO3009_GLOBAL_H

#include <stdbool.h>
#include <stdint.h>
#include "traffic_light.h"

typedef enum { AUTOMATIC, MANUAL, TUNING } Mode;
typedef enum { EDIT_RED, EDIT_GREEN, EDIT_AMBER } Field;
typedef struct { uint8_t red, green, amber; } Durations;
typedef struct {
    Mode mode;
    Phase phase;
    Durations active, draft;
    Field field;
    bool environment_page, invalid_edit, fault;
} Controller;
extern Controller controller;
void global_init(void);
void phase_set(Phase phase);
uint32_t phase_ticks(Phase phase);
bool durations_valid(Durations value);

#endif
