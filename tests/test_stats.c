/*
 * test_stats.c -- Member 3 tests (normal, boundary and invalid cases).
 *
 * Build (from the repository root):
 *   gcc -std=c99 -Wall -Wextra -I. -Iinclude tests/test_stats.c stats.c sim.c \
 *       road.c vehicle.c src/signal.c src/queue.c -o test_stats -lm
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "common.h"
#include "stats.h"
#include "sim.h"

static int tests_run = 0, tests_failed = 0;

static void check(const char *name, int ok)
{
    tests_run++;
    if (!ok) tests_failed++;
    printf("  [%s] %s\n", ok ? "PASS" : "FAIL", name);
}

static int close_to(double a, double b) { return fabs(a - b) < 1e-9; }

static Vehicle make(int id, VehicleType t, int wait)
{
    Vehicle v;
    memset(&v, 0, sizeof v);
    v.id = id;
    v.type = t;
    v.waitingTime = wait;
    return v;
}

int main(void)
{
    SimStats s, a[2], again;
    Vehicle v;
    Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH];
    const char *tmp  = "selftest_report.txt";
    const char *hist = "selftest_history.csv";
    int i, d, l;

    memset(lanes, 0, sizeof lanes);

    printf("Input validation\n");
    check("duration 10 accepted (lower boundary)",   validate_duration(10));
    check("duration 1000 accepted (upper boundary)", validate_duration(1000));
    check("duration 9 rejected",                     !validate_duration(9));
    check("duration 1001 rejected",                  !validate_duration(1001));
    check("duration -5 rejected",                    !validate_duration(-5));
    check("density 0 and 2 accepted", validate_density(0) && validate_density(2));
    check("density 3 and -1 rejected", !validate_density(3) && !validate_density(-1));

    printf("Statistics maths (hand-computed values)\n");
    stats_init(&s, "Test", MEDIUM, 100, 1);
    check("empty run: average wait is 0 (no divide by zero)",
          close_to(stats_avg_wait(&s), 0.0));
    check("empty run: emergency delay is 0",
          close_to(stats_emergency_delay(&s), 0.0));

    v = make(1, CAR, 4);        stats_record_departure(&s, &v);
    v = make(2, BUS, 10);       stats_record_departure(&s, &v);
    v = make(3, AMBULANCE, 1);  stats_record_departure(&s, &v);
    v = make(4, AMBULANCE, 3);  stats_record_departure(&s, &v);

    check("average wait = (4+10+1+3)/4 = 4.5", close_to(stats_avg_wait(&s), 4.5));
    check("maximum wait = 10",                 s.max_wait == 10);
    check("emergency delay = (1+3)/2 = 2.0",   close_to(stats_emergency_delay(&s), 2.0));
    check("emergency max wait = 3",            s.emergency_max_wait == 3);
    check("throughput = 4/100 = 0.04",         close_to(stats_throughput(&s), 0.04));

    lanes[NORTH][0].count = 2; stats_sample_lanes(&s, lanes);
    lanes[NORTH][0].count = 6; stats_sample_lanes(&s, lanes);
    lanes[NORTH][0].count = 4; stats_sample_lanes(&s, lanes);
    check("N-L1 density = (2+6+4)/3 = 4.0",    close_to(stats_lane_density(&s, 0), 4.0));
    check("max queue length = 6",              s.max_queue_overall == 6);
    check("invalid lane index returns 0",      close_to(stats_lane_density(&s, 99), 0.0));

    for (d = 0; d < NUM_APPROACHES; d++)
        for (l = 0; l < LANES_PER_APPROACH; l++)
            lanes[d][l].count = 1;
    stats_finish(&s, 50, lanes);
    check("finish: arrived stored",            s.arrived == 50);
    check("finish: remaining = 8 lanes x 1",   s.remaining == 8);

    printf("Simulation and comparison (real team code)\n");
    run_simulation(SIG_FIXED,    RUSH_HOUR, 200, 42, 0, &a[0]);
    run_simulation(SIG_ADAPTIVE, RUSH_HOUR, 200, 42, 0, &a[1]);
    check("same seed => same number of arrivals", a[0].arrived == a[1].arrived);
    check("departed + still queued = arrived (fixed)",
          a[0].departed + a[0].remaining == a[0].arrived);
    check("departed + still queued = arrived (adaptive)",
          a[1].departed + a[1].remaining == a[1].arrived);
    run_simulation(SIG_FIXED, RUSH_HOUR, 200, 42, 0, &again);
    check("same seed twice => identical result",
          again.arrived == a[0].arrived && again.total_wait == a[0].total_wait);
    check("best index picks lower average wait",
          stats_best_index(a, 2) ==
          (stats_avg_wait(&a[0]) <= stats_avg_wait(&a[1]) ? 0 : 1));
    check("best index of empty list is -1", stats_best_index(a, 0) == -1);

    printf("File handling\n");
    remove(tmp); remove(hist);
    check("report saved", stats_save_report(tmp, a, 2) == 0);
    {
        FILE *fp = fopen(tmp, "r");
        char line[256];
        int found = 0;
        while (fp && fgets(line, sizeof line, fp))
            if (strstr(line, "COMPARISON REPORT")) found = 1;
        if (fp) fclose(fp);
        check("report file contains the title", found);
    }
    check("report with 0 runs refused", stats_save_report(tmp, a, 0) == -1);
    check("unwritable path reported as error",
          stats_save_report("/no_such_dir/x/report.txt", a, 2) == -1);
    check("missing history file reported",
          stats_show_history(hist, stdout) == -1);
    for (i = 0; i < 2; i++)
        stats_append_history(hist, &a[i]);
    check("history round trip: 2 rows read back",
          stats_show_history(hist, stdout) == 2);
    remove(tmp); remove(hist);

    printf("\n%d tests, %d failed\n", tests_run, tests_failed);
    return tests_failed == 0 ? 0 : 1;
}
