#ifndef SYSTEM_H
#define SYSTEM_H

#include "data.h"

int generateAndAddSensorData(SensorList *list, int count);
int generateAndAddSensorDataForId(SensorList *list, int count, int sensorId);

#endif