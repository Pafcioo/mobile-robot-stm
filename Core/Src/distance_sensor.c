#include "distance_sensor.h"

int32_t offset_um;

VL53L0X_Error sensor_init(DistanceSensor* sensor)
{
  VL53L0X_Error Status = VL53L0X_ERROR_NONE;
  uint32_t refSpadCount;
  uint8_t isApertureSpads;
  uint8_t VhvSettings;
  uint8_t PhaseCal;
  sensor->distance_sensor.I2cDevAddr = 0x52;
  sensor->distance_sensor_init_status = VL53L0X_ERROR_UNDEFINED;
  sensor->ranging_status = VL53L0X_ERROR_UNDEFINED;
  sensor->range_mm = 0;
  Status = VL53L0X_DataInit(&sensor->distance_sensor);
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_StaticInit(&sensor->distance_sensor);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_PerformRefCalibration(&sensor->distance_sensor,
            &VhvSettings, &PhaseCal);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_PerformRefSpadManagement(&sensor->distance_sensor,
        		&refSpadCount, &isApertureSpads);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    FixPoint1616_t cal_dist = (100 * 65536);
    Status = VL53L0X_PerformOffsetCalibration(&sensor->distance_sensor, cal_dist, &offset_um);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_SetDeviceMode(&sensor->distance_sensor, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
  }
  if(Status == VL53L0X_ERROR_NONE)
  {
    Status = VL53L0X_StartMeasurement(&sensor->distance_sensor);
  }
  sensor->distance_sensor_init_status = Status;
  return Status;
}

VL53L0X_Error continuous_measure(DistanceSensor* sensor)
{
  VL53L0X_Error Status = VL53L0X_ERROR_NONE;
  sensor->new_data = false;
  if(sensor->distance_sensor_init_status == VL53L0X_ERROR_NONE)
  {
    uint8_t data_ready = 0;
    Status = VL53L0X_GetMeasurementDataReady(&sensor->distance_sensor, &data_ready);
    if(Status == VL53L0X_ERROR_NONE && data_ready==1)
    {
      Status = VL53L0X_GetRangingMeasurementData(&sensor->distance_sensor,
        &sensor->ranging_measurement_data);
      if(Status == VL53L0X_ERROR_NONE){
        if(sensor->ranging_measurement_data.RangeStatus == 0)
        {
          sensor->new_data = true;
          sensor->range_mm = sensor->ranging_measurement_data.RangeMilliMeter;
        }
        Status = VL53L0X_ClearInterruptMask(&sensor->distance_sensor, VL53L0X_REG_SYSTEM_INTERRUPT_GPIO_NEW_SAMPLE_READY);
      }
    }
  }
  else{
    return VL53L0X_ERROR_CONTROL_INTERFACE;
  }
  return Status;
}