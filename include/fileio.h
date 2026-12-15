#ifndef FILEIO_H
#define FILEIO_H

#include <stddef.h>
#include "sensor.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*SensorTextWriter)(void *context, const char *text, size_t size);

int writeSensorRecords(const SensorData *records, int count,
                       SensorTextWriter writeText, void *context);

#ifdef __cplusplus
}
#endif

#endif
