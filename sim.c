/*
 * sim.c -- one full simulation run (moved out of main.c so the menu and the
 * tests can both use it).
 */
#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "road.h"
#include "vehicle.h"
#include "signal.h"
#include "stats.h"
#include "sim.h"

#define MAX_DEPARTED 16     /* 4 approaches x 2 lanes x DISCHARGE_RATE fits */

const char *strategy_name(Strategy strat)
{
    return strat == SIG_FIXED ? "Fixed" : "Adaptive";
}

void run_simulation(Strategy strat, Density d, int steps,
                    unsigned int seed, int show_road, SimStats *out)
{
    Road road;
    Signal sig;
    Vehicle departed[MAX_DEPARTED];
    int nextId = 1;
    int t, i, n;

    stats_init(out, strategy_name(strat), d, steps, seed);

    srand(seed);
    initRoad(&road);
    signal_init(&sig, 10, 5, 20);      /* fixedGreen, minGreen, maxGreen */

    for (t = 0; t < steps; t++) {
        generateVehicles(&road, d, t, &nextId);
        signal_step(&sig, road.lanes, strat);

        n = process_departures(road.lanes, &sig, t, departed, MAX_DEPARTED);
        for (i = 0; i < n; i++)
            stats_record_departure(out, &departed[i]);

        stats_sample_lanes(out, road.lanes);
    }

    /* nextId-1 = vehicles that actually joined a queue */
    stats_finish(out, nextId - 1, road.lanes);

    if (show_road)
        displayRoad(&road);
}
