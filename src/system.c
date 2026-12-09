#include <stdio.h>
#include "sensor.h"
#include "data.h"
#include "simulation.h"
static int generateBatch(SensorList *list, int count, int fixedId)
{
    if (list == NULL || count < 0) {
        return -1;
    }

    for (int added = 0; added < count; added++) {
        SensorData data = {0};
        const int id = fixedId > 0 ? fixedId : list->size + 1;

        generateSensorData(&data, id);
        if (!addNode(list, data)) {
            return added;
        }
    }
    return count;
}

int generateAndAddSensorData(SensorList *list, int count)
{
    return generateBatch(list, count, 0);
}

int generateAndAddSensorDataForId(SensorList *list, int count, int sensorId)
{
    if (sensorId <= 0) {
        return -1;
    }
    return generateBatch(list, count, sensorId);
}