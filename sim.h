/*
 * sim.h
 * One full simulation run, wired to Member 1 (road, vehicles),
 * Member 2 (signals, queues) and Member 3 (stats).
 */
#ifndef SIM_H
#define SIM_H

#include "common.h"
#include "signal.h"
#include "stats.h"

const char *strategy_name(Strategy strat);

/* Runs one simulation and fills *out with its statistics.
 * The same seed gives the same vehicle arrivals, so strategies can be
 * compared fairly. If show_road is non-zero the final queues are printed. */
void run_simulation(Strategy strat, Density d, int steps,
                    unsigned int seed, int show_road, SimStats *out);

#endif
