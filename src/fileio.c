#include <stdio.h>
#include "fileio.h"

int writeSensorRecords(const SensorData *records, int count,
                       SensorTextWriter writeText, void *context)
{
    if (records == NULL || count <= 0 || writeText == NULL) {
        return 0;
    }

    char heading[256];
    const int headingLength = snprintf(
        heading, sizeof heading,
        "%-11s %-15s %-18s %-14s %-20s %s\n",
        "sensor_id", "temperature_C", "humidity_percent",
        "pressure_kPa", "collected_at", "alarm_flag");

    if (headingLength < 0 || (size_t)headingLength >= sizeof heading ||
        !writeText(context, heading, (size_t)headingLength)) {
        return 0;
    }

    for (int i = 0; i < count; ++i) {
        const SensorData *record = &records[i];
        char line[256];
        const int length = snprintf(line, sizeof line,
            "%-11d %-15.2f %-18.2f %-14.2f %-20.19s %d\n",
            record->id, record->temperature, record->humidity,
            record->pressure, record->time, record->alarmFlag);

        if (length < 0 || (size_t)length >= sizeof line ||
            !writeText(context, line, (size_t)length)) {
            return 0;
        }
    }
    return 1;
}
