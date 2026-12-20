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

#endif