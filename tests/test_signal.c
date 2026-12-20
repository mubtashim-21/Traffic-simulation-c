#include <stdio.h>
#include "signal.h"
#include "queue.h"

int main(void)
{
    Signal s;
    int t;

    signal_init(&s, 5, 3, 10);
    printf("Start: N green = %d (expect 1), E green = %d (expect 0)\n",
           is_green(&s, NORTH), is_green(&s, EAST));

    for (t = 1; t <= 5; t++)
        signal_update_fixed(&s);
    printf("After 5 steps: N green = %d (expect 0), E green = %d (expect 1)\n",
           is_green(&s, NORTH), is_green(&s, EAST));

    for (t = 1; t <= 5; t++)
        signal_update_fixed(&s);
    printf("After 10 steps: N green = %d (expect 1), E green = %d (expect 0)\n",
           is_green(&s, NORTH), is_green(&s, EAST));

     {
        Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH];
        Vehicle departed[10], v;
        Signal s2;
        int d, l, n;

        for (d = 0; d < NUM_APPROACHES; d++)
            for (l = 0; l < LANES_PER_APPROACH; l++)
                queue_init(&lanes[d][l]);

        signal_init(&s2, 5, 3, 10);          

        v.id = 1; v.type = CAR; v.lane = 0; v.arrivalTime = 2;
        enqueue(&lanes[NORTH][0], v);    
        v.id = 2; v.arrivalTime = 3;
        enqueue(&lanes[EAST][0], v);       

        n = process_departures(lanes, &s2, 10, departed, 10);
        printf("Departed: %d (expect 1)\n", n);
        printf("Wait time: %d (expect 8)\n", departed[0].waitingTime);
        printf("East queue still: %d (expect 1)\n", queue_size(&lanes[EAST][0]));

        n = process_departures(lanes, &s2, 11, departed, 10);
        printf("Empty lane departed: %d (expect 0)\n", n);
    }


     {
        Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH];
        Signal s3;
        Vehicle v;
        int d, l, i;

        for (d = 0; d < NUM_APPROACHES; d++)
            for (l = 0; l < LANES_PER_APPROACH; l++)
                queue_init(&lanes[d][l]);

        signal_init(&s3, 5, 3, 10);         

        v.type = CAR; v.arrivalTime = 0;
        for (i = 0; i < 2; i++)  enqueue(&lanes[NORTH][0], v);
        for (i = 0; i < 20; i++) enqueue(&lanes[EAST][0], v);

        signal_update_adaptive(&s3, lanes);
        signal_update_adaptive(&s3, lanes);
        printf("Before minGreen: N green = %d (expect 1)\n", is_green(&s3, NORTH));

        signal_update_adaptive(&s3, lanes);
        printf("After minGreen, EW busier: E green = %d (expect 1)\n", is_green(&s3, EAST));
    }

      {
        Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH];
        Signal s4;
        Vehicle v;
        int d, l, a;

        for (d = 0; d < NUM_APPROACHES; d++)
            for (l = 0; l < LANES_PER_APPROACH; l++)
                queue_init(&lanes[d][l]);

        signal_init(&s4, 5, 3, 10);         

        a = find_emergency_approach(lanes);
        printf("No emergency: %d (expect -1)\n", a);

        v.id = 7; v.type = AMBULANCE; v.arrivalTime = 0;
        enqueue(&lanes[EAST][1], v);

        a = find_emergency_approach(lanes);
        printf("Emergency approach: %d (expect %d)\n", a, EAST);

        apply_preemption(&s4, a);
        printf("E green after preempt: %d (expect 1)\n", is_green(&s4, EAST));
        printf("Preempted flag: %d (expect 1)\n", s4.preempted);

        apply_preemption(&s4, -1);
        printf("Flag after clear: %d (expect 0)\n", s4.preempted);
    }

        /* signal_step test */
    {
        Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH];
        Signal s5;
        Vehicle v;
        int d, l, t;

        for (d = 0; d < NUM_APPROACHES; d++)
            for (l = 0; l < LANES_PER_APPROACH; l++)
                queue_init(&lanes[d][l]);

        signal_init(&s5, 5, 3, 10);         

        for (t = 0; t < 5; t++)
            signal_step(&s5, lanes, SIG_FIXED);
        printf("Step fixed, after 5: E green = %d (expect 1)\n", is_green(&s5, EAST));

        v.id = 9; v.type = AMBULANCE; v.arrivalTime = 0;
        enqueue(&lanes[NORTH][0], v);
        signal_step(&s5, lanes, SIG_FIXED);
        printf("Step with ambulance N: N green = %d (expect 1)\n", is_green(&s5, NORTH));
        printf("Preempted: %d (expect 1)\n", s5.preempted);
    }
    return 0;
}