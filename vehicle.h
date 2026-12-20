#ifndef VEHICLE_H
#define VEHICLE_H

#include "common.h"

VehicleType randomVehicleType(void);
Vehicle createVehicle(int id, int lane, int time);
const char *vehicleTypeName(VehicleType t);

#endif