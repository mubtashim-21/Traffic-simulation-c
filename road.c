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