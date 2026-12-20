#ifndef COMMON_H
#define COMMON_H

#define LANES_PER_APPROACH 2
#define MAX_QUEUE 50

typedef enum { NORTH, SOUTH, EAST, WEST, NUM_APPROACHES } Direction;
typedef enum { MOTORCYCLE, CAR, BUS, TRUCK, AMBULANCE } VehicleType;
typedef enum { LOW, MEDIUM, RUSH_HOUR } Density;

typedef struct {
    int id;
    VehicleType type;
    int lane;
    int arrivalTime;
    int waitingTime;
} Vehicle;

typedef struct {
    Vehicle queue[MAX_QUEUE];   // circular queue
    int front, rear, count;
} Lane;

typedef struct {
    Lane lanes[NUM_APPROACHES][LANES_PER_APPROACH];
} Road;

#endif