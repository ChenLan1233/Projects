#include <stdio.h>
#include "fileio.h"

int writeSensorRecords(const SensorData *records, int count,
                       SensorTextWriter writeText, void *context)
{
    if (records == NULL || count <= 0 || writeText == NULL) {
        return 0;
    }

    const char heading[] =
        "sensor_id\ttemperature_C\thumidity_percent\tpressure_kPa\tcollected_at\talarm_flag\n";
    if (!writeText(context, heading, sizeof heading - 1)) {
        return 0;
    }

    for (int i = 0; i < count; ++i) {
        const SensorData *record = &records[i];
        char line[256];
        const int length = snprintf(line, sizeof line,
            "%d\t%.2f\t%.2f\t%.2f\t%.19s\t%d\n",
            record->id, record->temperature, record->humidity,
            record->pressure, record->time, record->alarmFlag);

        if (length < 0 || (size_t)length >= sizeof line ||
            !writeText(context, line, (size_t)length)) {
            return 0;
        }
    }
    return 1;
}
