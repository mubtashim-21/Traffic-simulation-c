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