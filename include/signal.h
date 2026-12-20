#ifndef SIGNAL_H
#define SIGNAL_H

#include "common.h"

typedef enum { PHASE_NS, PHASE_EW } Phase;
typedef enum { SIG_FIXED, SIG_ADAPTIVE } Strategy;

typedef struct {
    Phase current;
    int timeInPhase;
    int minGreen;
    int maxGreen;
    int fixedGreen;
    int preempted;
} Signal;

void signal_init(Signal *s, int fixedGreen, int minGreen, int maxGreen);
void signal_update_fixed(Signal *s);
int  is_green(const Signal *s, Direction d);

#define DISCHARGE_RATE 1

int process_departures(Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH],
                       const Signal *s, int currentTime,
                       Vehicle departed[], int maxDeparted);
void signal_update_adaptive(Signal *s,
                            Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH]);
                    
int  find_emergency_approach(Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH]);
void apply_preemption(Signal *s, int approach);

void signal_step(Signal *s,
                 Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH],
                 Strategy strat);
#endif