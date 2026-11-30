#include <stdlib.h>
#include <time.h>
#include "sensor.h"
#include "simulation.h"

void generateSensorData(SensorData *data, int id) {
    if (data == NULL) {
        return;
    }
    data->id = id;
    data->temperature = rand() % 4001 / 100.f;
    data->humidity = rand() % 6001 / 100.f + 20.f;
    data->pressure = rand() % 2001 / 100.f + 90.f;
    data->alarmFlag = 0;
    time_t currentTime = time(NULL);
    struct tm * localTime = localtime(&currentTime);
        if (localTime != NULL) {   
        strftime(data->time, sizeof(data->time),
             "%Y-%m-%d %H:%M:%S", localTime);
    } else {
        data->time[0] = 0;
    }
}