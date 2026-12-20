#include <stdlib.h>
#include "vehicle.h"
VehicleType randomVehicleType(void)
{
    int r = rand() % 100;

    if (r < 35) return MOTORCYCLE;
    if (r < 75) return CAR;
    if (r < 85) return BUS;
    if (r < 98) return TRUCK;
    return AMBULANCE;
}
Vehicle createVehicle(int id, int lane, int time)
{
    Vehicle v;
    v.id = id;
    v.type = randomVehicleType();
    v.lane = lane;
    v.arrivalTime = time;
    v.waitingTime = 0;
    return v;
}
const char *vehicleTypeName(VehicleType t)
{
    switch (t) {
        case MOTORCYCLE: return "Motorcycle";
        case CAR:        return "Car";
        case BUS:        return "Bus";
        case TRUCK:      return "Truck";
        case AMBULANCE:  return "Ambulance";
        default:         return "Unknown";
    }
}