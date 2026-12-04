#ifndef CO3009_DIAGNOSTIC_H
#define CO3009_DIAGNOSTIC_H

#include <stdbool.h>
#include <stdint.h>
typedef struct {
    uint8_t acknowledged[16], count, road, raw_code, raw_levels, pressed;
    bool scan_done;
} BenchState;
extern volatile BenchState bench;
bool diagnostic_start(void);

#endif
