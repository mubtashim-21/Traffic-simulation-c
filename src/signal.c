#include "signal.h"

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