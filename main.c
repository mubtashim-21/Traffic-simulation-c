#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "road.h"
#include "vehicle.h"
#include "signal.h"

#define MAX_DEPARTED 16

/* Runs one full simulation with the given strategy.
   The same seed gives the same vehicle arrivals, so strategies can be compared fairly. */
static void runSimulation(Strategy strat, Density d, int steps, unsigned int seed)
{
    Road road;
    Signal sig;
    Vehicle departed[MAX_DEPARTED];
    int nextId = 1;
    int totalDeparted = 0;
    long totalWait = 0;

    srand(seed);
    initRoad(&road);
    signal_init(&sig, 10, 5, 20);      /* fixedGreen, minGreen, maxGreen */

    for (int t = 0; t < steps; t++) {
        generateVehicles(&road, d, t, &nextId);
        signal_step(&sig, road.lanes, strat);

        int n = process_departures(road.lanes, &sig, t, departed, MAX_DEPARTED);
        for (int i = 0; i < n; i++) {
            totalDeparted++;
            totalWait += departed[i].waitingTime;
        }
    }

    printf("Strategy: %s\n", strat == SIG_FIXED ? "Fixed" : "Adaptive");
    displayRoad(&road);
    printf("Vehicles created : %d\n", nextId - 1);
    printf("Vehicles departed: %d\n", totalDeparted);
    if (totalDeparted > 0) {
        printf("Average waiting time: %.2f\n", (double)totalWait / totalDeparted);
    }
    printf("\n");
}

int main(void)
{
    runSimulation(SIG_FIXED, RUSH_HOUR, 100, 42);
    runSimulation(SIG_ADAPTIVE, RUSH_HOUR, 100, 42);
    return 0;
}