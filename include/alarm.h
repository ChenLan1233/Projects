#ifndef ALARM_H
#define ALARM_H

#include "sensor.h"

#define ALARM_TEMPERATURE (1 << 0)
#define ALARM_HUMIDITY (1 << 1)
#define ALARM_PRESSURE (1 << 2)

typedef struct {
    float temperatureMax;
    float temperatureMin;
    float humidityMax;
    float humidityMin;
    float pressureMax;
    float pressureMin;
} AlarmThreshold;

void detectAlarm(SensorData *data, const AlarmThreshold *threshold);
void printAlarm(SensorData *data);

#endif