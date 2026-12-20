#include <stdio.h>
#include <stdlib.h>
#include "road.h"
#include "vehicle.h"
void initRoad(Road *road)
{
    for (int a = 0; a < NUM_APPROACHES; a++) {
        for (int l = 0; l < LANES_PER_APPROACH; l++) {
            road->lanes[a][l].front = 0;
            road->lanes[a][l].rear = 0;
            road->lanes[a][l].count = 0;
        }
    }
}
int enqueueVehicle(Lane *lane, Vehicle v)
{
    if (lane->count == MAX_QUEUE) {
        return 0;                       
    }

    lane->queue[lane->rear] = v;        
    lane->rear = (lane->rear + 1) % MAX_QUEUE;   
    lane->count++;                      
    return 1;
}
void generateVehicles(Road *road, Density d, int time, int *nextId)
{
    int rate;

    if (d == LOW)         rate = 10;
    else if (d == MEDIUM) rate = 25;
    else                  rate = 45;

    for (int a = 0; a < NUM_APPROACHES; a++) {
        for (int l = 0; l < LANES_PER_APPROACH; l++) {
            if (rand() % 100 < rate) {
                Vehicle v = createVehicle(*nextId, l, time);
                if (enqueueVehicle(&road->lanes[a][l], v)) {
                    (*nextId)++;        
                }
            }
        }
    
    }
}
void displayRoad(const Road *road)
{
    const char *names[NUM_APPROACHES] = { "North", "South", "East", "West" };

    for (int a = 0; a < NUM_APPROACHES; a++) {
        printf("%s approach\n", names[a]);
        for (int l = 0; l < LANES_PER_APPROACH; l++) {
            const Lane *lane = &road->lanes[a][l];
            printf("  Lane %d [%2d]: ", l, lane->count);
            for (int i = 0; i < lane->count; i++) {
                printf("#");
            }
            printf("\n");
        }
    }
}