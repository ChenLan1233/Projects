#include <stdio.h>
#include "alarm.h"
void detectAlarm(SensorData *data, const AlarmThreshold *threshold) {
    if (data == NULL || threshold == NULL) {
        return;
    }
    data->alarmFlag = 0;
    if (data->temperature > threshold->temperatureMax ||
        data->temperature < threshold->temperatureMin) {
        data->alarmFlag |= ALARM_TEMPERATURE;
    }
    if (data->humidity > threshold->humidityMax ||
        data->humidity < threshold->humidityMin) {
        data->alarmFlag |= ALARM_HUMIDITY;
    }
    if (data->pressure > threshold->pressureMax ||
        data->pressure < threshold->pressureMin) {
        data->alarmFlag |= ALARM_PRESSURE;
    }
}
void printAlarm(SensorData *data) {
    if (data == NULL) {
        return;
    }
    printf("%d\n", data->alarmFlag);
    if (data->alarmFlag & ALARM_TEMPERATURE) {
        printf("Temperature abnormal!\n");
    }
    if (data->alarmFlag & ALARM_HUMIDITY) {
        printf("Humidity abnormal!\n");
    }
    if (data->alarmFlag & ALARM_PRESSURE) {
        printf("Pressure abnormal!\n");
    }
    if (data->alarmFlag == 0) {
        printf("Normal\n");
    }
}