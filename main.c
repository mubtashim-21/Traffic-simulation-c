/*
 * main.c -- menu: run a strategy, compare strategies, view saved history.
 */
#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "road.h"
#include "vehicle.h"
#include "signal.h"
#include "stats.h"
#include "sim.h"

#define REPORT_FILE   "traffic_report.txt"
#define HISTORY_FILE  "traffic_history.csv"

/* ---------- safe input ---------- */

/* Reads a whole line and converts it.
 * Returns 1 for a clean integer, 0 for bad input, -1 on end of input. */
static int read_int(const char *prompt, int *value)
{
    char buf[64], *end;
    long x;

    printf("%s", prompt);
    if (fgets(buf, sizeof buf, stdin) == NULL)
        return -1;
    x = strtol(buf, &end, 10);
    if (end == buf)
        return 0;
    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')
        end++;
    if (*end != '\0')
        return 0;
    if (x < -1000000L || x > 1000000L)
        return 0;
    *value = (int)x;
    return 1;
}

/* asks for density, duration and seed; returns 0 on end of input */
static int ask_parameters(Density *density, int *duration, unsigned int *seed)
{
    int r, v;

    for (;;) {
        printf("\nDensity: 0 = Low, 1 = Medium, 2 = Rush hour\n");
        r = read_int("Choose density: ", &v);
        if (r < 0) return 0;
        if (r == 1 && validate_density(v)) { *density = (Density)v; break; }
        printf("Invalid density. Enter 0, 1 or 2.\n");
    }
    for (;;) {
        char p[80];
        snprintf(p, sizeof p, "Duration in time steps (%d-%d): ",
                 MIN_DURATION, MAX_DURATION);
        r = read_int(p, &v);
        if (r < 0) return 0;
        if (r == 1 && validate_duration(v)) { *duration = v; break; }
        printf("Invalid duration. Enter a whole number from %d to %d.\n",
               MIN_DURATION, MAX_DURATION);
    }
    for (;;) {
        r = read_int("Random seed (positive number): ", &v);
        if (r < 0) return 0;
        if (r == 1 && v > 0) { *seed = (unsigned int)v; break; }
        printf("Invalid seed. Enter a positive whole number.\n");
    }
    return 1;
}

/* ---------- menu actions ---------- */

static void run_single(void)
{
    int duration, v, r;
    Density density;
    unsigned int seed;
    Strategy strat;
    SimStats s;

    printf("\n0 = Fixed-time, 1 = Adaptive\n");
    for (;;) {
        r = read_int("Choose strategy: ", &v);
        if (r < 0) return;
        if (r == 1 && (v == 0 || v == 1)) break;
        printf("Invalid strategy. Enter 0 or 1.\n");
    }
    strat = (v == 0) ? SIG_FIXED : SIG_ADAPTIVE;

    if (!ask_parameters(&density, &duration, &seed))
        return;

    run_simulation(strat, density, duration, seed, 1, &s);
    printf("\n");
    stats_print(&s, stdout);
    if (stats_append_history(HISTORY_FILE, &s) == 0)
        printf("\nRun saved to %s\n", HISTORY_FILE);
    else
        printf("\nWarning: could not write %s\n", HISTORY_FILE);
}

static void run_comparison(void)
{
    int duration, i;
    Density density;
    unsigned int seed;
    SimStats res[2];

    if (!ask_parameters(&density, &duration, &seed))
        return;

    for (i = 0; i < 2; i++) {
        run_simulation(i == 0 ? SIG_FIXED : SIG_ADAPTIVE,
                       density, duration, seed, 0, &res[i]);
        stats_append_history(HISTORY_FILE, &res[i]);
    }

    printf("\nSame seed (%u) for both strategies.\n\n", seed);
    stats_print_comparison(res, 2, stdout);

    if (stats_save_report(REPORT_FILE, res, 2) == 0)
        printf("\nFull report saved to %s\n", REPORT_FILE);
    else
        printf("\nError: could not write %s\n", REPORT_FILE);
}

static void view_history(void)
{
    printf("\n");
    if (stats_show_history(HISTORY_FILE, stdout) < 0)
        printf("No history file yet. Run a simulation first.\n");
}

int main(void)
{
    int choice, r;

    for (;;) {
        printf("\n=== Traffic Management and Simulation System ===\n");
        printf("1. Run one strategy\n");
        printf("2. Compare Fixed vs Adaptive (same seed) and save report\n");
        printf("3. View saved run history\n");
        printf("0. Exit\n");
        r = read_int("Choice: ", &choice);
        if (r < 0) break;
        if (r == 0) { printf("Invalid input. Enter a number from the menu.\n"); continue; }

        switch (choice) {
        case 1: run_single();     break;
        case 2: run_comparison(); break;
        case 3: view_history();   break;
        case 0: printf("Goodbye.\n"); return 0;
        default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
