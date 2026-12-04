#include "traffic_light.h"
#include "board.h"
#include "board_config.h"

#define ENCODING_OK(a,b,c,d) ((a)<4 && (b)<4 && (c)<4 && (d)<4 && \
    ((1u<<(a)) | (1u<<(b)) | (1u<<(c)) | (1u<<(d))) == 15u)
_Static_assert(ENCODING_OK(TL1_RED_CODE,TL1_AMBER_CODE,TL1_GREEN_CODE,TL1_OFF_CODE),
               "Road 1 needs four distinct two-bit codes");
_Static_assert(ENCODING_OK(TL2_RED_CODE,TL2_AMBER_CODE,TL2_GREEN_CODE,TL2_OFF_CODE),
               "Road 2 needs four distinct two-bit codes");

typedef struct { uint8_t first, second; char symbol1, symbol2; } Pair;
static const Pair pairs[PHASE_COUNT] = {
    [ALL_RED]  = {TL1_RED_CODE,   TL2_RED_CODE,   'R', 'R'},
    [R1_GREEN] = {TL1_GREEN_CODE, TL2_RED_CODE,   'G', 'R'},
    [R1_AMBER] = {TL1_AMBER_CODE, TL2_RED_CODE,   'A', 'R'},
    [R2_GREEN] = {TL1_RED_CODE,   TL2_GREEN_CODE, 'R', 'G'},
    [R2_AMBER] = {TL1_RED_CODE,   TL2_AMBER_CODE, 'R', 'A'}
};
static const Pair *pair_for(Phase phase) {
    return &pairs[(unsigned)phase < PHASE_COUNT ? phase : ALL_RED];
}
void traffic_apply(Phase phase) {
    const Pair *p = pair_for(phase);
    board_lamps(p->first, p->second);
}
void traffic_symbols(Phase phase, char *road1, char *road2) {
    const Pair *p = pair_for(phase);
    *road1 = p->symbol1;
    *road2 = p->symbol2;
}
Phase traffic_next(Phase phase) {
    return (phase == R2_AMBER || phase == ALL_RED) ? R1_GREEN : (Phase)(phase + 1);
}
