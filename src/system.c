#include <stdio.h>
#include "sensor.h"
#include "data.h"
#include "simulation.h"
int generateAndAddSensorData(SensorList *list, int count) {
    if (list == NULL || count < 0) {
        return -1;
    }
    int i, added = 0;
    for(i = 0; i < count; i++) {
        SensorData data;
        generateSensorData(&data, list->size + 1);
        if (!addNode(list, data)) {
            printf("Failed to add sensor data.\n");
            return added;
        }
        added++;
    }
    return added;
}