#ifndef CO3009_TRAFFIC_LIGHT_H
#define CO3009_TRAFFIC_LIGHT_H

typedef enum { ALL_RED, R1_GREEN, R1_AMBER, R2_GREEN, R2_AMBER, PHASE_COUNT } Phase;
void traffic_apply(Phase phase);
Phase traffic_next(Phase phase);
void traffic_symbols(Phase phase, char *road1, char *road2);

#endif
