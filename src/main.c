#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "sensor.h"
#include "data.h"
#include "system.h"

int main(void) {
    srand((unsigned int)time(NULL));
    SensorList list;
    initList(&list);
    printf("========== Sensor Monitoring System ==========\n");
    printf("Please enter the number of sensor records to generate: ");
    int count;
    if(scanf("%d", &count) != 1 || count <= 0) {
        printf("Invalid input! Please enter a positive integer.\n");
        freeList(&list);
        return 1;
    }
    int result = generateAndAddSensorData(&list, count);
    if (result < 0) {
        printf("Failed to generate sensor data.\n");
        freeList(&list);
        return 1;
    }
    printf("\nSuccessfully added %d records.\n", result);
    printf("Current list size: %d\n", list.size);
    printForward(&list);
    freeList(&list);
}