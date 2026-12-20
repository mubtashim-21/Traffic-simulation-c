#include "signal.h"
#include "queue.h"


void signal_init(Signal *s, int fixedGreen, int minGreen, int maxGreen)
{
    s->current = PHASE_NS;
    s->timeInPhase = 0;
    s->fixedGreen = fixedGreen;
    s->minGreen = minGreen;
    s->maxGreen = maxGreen;
    s->preempted = 0;
}

void signal_update_fixed(Signal *s)
{
    s->timeInPhase++;
    if (s->timeInPhase >= s->fixedGreen) {
        s->current = (s->current == PHASE_NS) ? PHASE_EW : PHASE_NS;
        s->timeInPhase = 0;
    }
}

int is_green(const Signal *s, Direction d)
{
    if (s->current == PHASE_NS)
        return (d == NORTH || d == SOUTH);
    return (d == EAST || d == WEST);
}

int process_departures(Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH],
                       const Signal *s, int currentTime,
                       Vehicle departed[], int maxDeparted)
{
    int d, l, k;
    int n = 0;
    Vehicle v;

    for (d = 0; d < NUM_APPROACHES; d++) {
        if (!is_green(s, (Direction)d))
            continue;

        for (l = 0; l < LANES_PER_APPROACH; l++) {
            for (k = 0; k < DISCHARGE_RATE; k++) {
                if (!dequeue(&lanes[d][l], &v))
                    break;                   
                v.waitingTime = currentTime - v.arrivalTime;
                if (n < maxDeparted)
                    departed[n++] = v;
            }
        }
    }
    return n;
}

static int approach_density(Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH],
                            Direction d)
{
    int l, total = 0;
    for (l = 0; l < LANES_PER_APPROACH; l++)
        total += queue_size(&lanes[d][l]);
    return total;
}

void signal_update_adaptive(Signal *s,
                            Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH])
{
    int nsDensity, ewDensity;
    int currentDensity, otherDensity;

    s->timeInPhase++;

    nsDensity = approach_density(lanes, NORTH) + approach_density(lanes, SOUTH);
    ewDensity = approach_density(lanes, EAST)  + approach_density(lanes, WEST);

    if (s->current == PHASE_NS) {
        currentDensity = nsDensity;
        otherDensity = ewDensity;
    } else {
        currentDensity = ewDensity;
        otherDensity = nsDensity;
    }

    if (s->timeInPhase >= s->maxGreen) {
        s->current = (s->current == PHASE_NS) ? PHASE_EW : PHASE_NS;
        s->timeInPhase = 0;
        return;
    }

    if (s->timeInPhase >= s->minGreen && otherDensity > currentDensity) {
        s->current = (s->current == PHASE_NS) ? PHASE_EW : PHASE_NS;
        s->timeInPhase = 0;
    }
}

int find_emergency_approach(Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH])
{
    int d, l;

    for (d = 0; d < NUM_APPROACHES; d++)
        for (l = 0; l < LANES_PER_APPROACH; l++)
            if (queue_has_emergency(&lanes[d][l]))
                return d;
    return -1;         
}

void apply_preemption(Signal *s, int approach)
{
    Phase needed;

    if (approach < 0) {
        s->preempted = 0;      
        return;
    }

    needed = (approach == NORTH || approach == SOUTH) ? PHASE_NS : PHASE_EW;

    if (s->current != needed) {
        s->current = needed;
        s->timeInPhase = 0;
    }
    s->preempted = 1;
}

void signal_step(Signal *s,
                 Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH],
                 Strategy strat)
{
    int emergencyApproach = find_emergency_approach(lanes);

    if (emergencyApproach >= 0) {
        apply_preemption(s, emergencyApproach);
        s->timeInPhase++;
        return;
    }

    apply_preemption(s, -1);        

    if (strat == SIG_ADAPTIVE)
        signal_update_adaptive(s, lanes);
    else
        signal_update_fixed(s);
}