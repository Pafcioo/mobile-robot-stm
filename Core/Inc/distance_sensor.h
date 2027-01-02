#ifndef DISTANCE_SENSOR
#define DISTANCE_SENSOR

#include "main.h"
#include "vl53l0x_api.h"
#include <stdbool.h>

typedef struct{
    VL53L0X_Dev_t distance_sensor;
    VL53L0X_Error distance_sensor_init_status;
    uint16_t range_mm;
    bool new_data;
    uint8_t errors;
    VL53L0X_Error ranging_status;
    VL53L0X_RangingMeasurementData_t ranging_measurement_data;
} DistanceSensor;

VL53L0X_Error sensor_init(DistanceSensor* sensor);

VL53L0X_Error continuous_measure(DistanceSensor* sensor);

#endif