#ifndef ROAD_H
#define ROAD_H

#include "common.h"

void initRoad(Road *road);
int enqueueVehicle(Lane *lane, Vehicle v);
void generateVehicles(Road *road, Density d, int time, int *nextId);
void displayRoad(const Road *road);

#endif