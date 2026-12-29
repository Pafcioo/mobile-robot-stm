#include "vl53l0x_platform.h"
#include "i2c.h"


VL53L0X_Error VL53L0X_WriteMulti(VL53L0X_DEV Dev, uint8_t index, uint8_t *pdata, uint32_t count)
{
    HAL_StatusTypeDef st = HAL_I2C_Mem_Write(&hi2c1, Dev->I2cDevAddr, index, I2C_MEMADD_SIZE_8BIT, pdata, count, 100);
    if(st == HAL_OK)
    {
        return VL53L0X_ERROR_NONE;
    }
    else{
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
    
}

VL53L0X_Error VL53L0X_ReadMulti(VL53L0X_DEV Dev, uint8_t index, uint8_t *pdata, uint32_t count)
{
    HAL_StatusTypeDef st = HAL_I2C_Mem_Read(&hi2c1, Dev->I2cDevAddr, index, I2C_MEMADD_SIZE_8BIT, pdata, count, 100);
    if(st == HAL_OK)
    {
        return VL53L0X_ERROR_NONE;
    }
    else{
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
   
}

VL53L0X_Error VL53L0X_RdByte(VL53L0X_DEV Dev, uint8_t index, uint8_t* data)
{
    HAL_StatusTypeDef st = HAL_I2C_Mem_Read(&hi2c1, Dev->I2cDevAddr, index, I2C_MEMADD_SIZE_8BIT, data, 1, 100);
    if(st == HAL_OK)
    {
        return VL53L0X_ERROR_NONE;
    }
    else{
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
}

VL53L0X_Error VL53L0X_WrByte(VL53L0X_DEV Dev, uint8_t index, uint8_t data)
{
    HAL_StatusTypeDef st = HAL_I2C_Mem_Write(&hi2c1, Dev->I2cDevAddr, index, I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
    if(st == HAL_OK)
    {
        return VL53L0X_ERROR_NONE;
    }
    else{
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
}

VL53L0X_Error VL53L0X_WrWord(VL53L0X_DEV Dev, uint8_t index, uint16_t data)
{
    uint8_t b[2];
    b[0] = (uint8_t)(data >> 8);
    b[1] = (uint8_t)(data & 0xFF);
    VL53L0X_Error write_bytes = VL53L0X_WriteMulti(Dev, index, b, 2);
    if(write_bytes != VL53L0X_ERROR_NONE)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
    else{
        return VL53L0X_ERROR_NONE;
    }
}

VL53L0X_Error VL53L0X_WrDWord(VL53L0X_DEV Dev, uint8_t index, uint32_t data)
{
    uint8_t b[4];
    b[0] = (uint8_t)((data >> 24) & 0xFF);
    b[1] = (uint8_t)((data >> 16) & 0xFF);
    b[2] = (uint8_t)((data >> 8) & 0xFF);
    b[3] = (uint8_t)(data & 0xFF);
    VL53L0X_Error write_bytes = VL53L0X_WriteMulti(Dev, index, b, 4);
    if(write_bytes != VL53L0X_ERROR_NONE)
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
    else{
        return VL53L0X_ERROR_NONE;
    }
}

VL53L0X_Error VL53L0X_RdWord(VL53L0X_DEV Dev, uint8_t index, uint16_t *data)
{
    uint8_t b[2];
    VL53L0X_Error read_bytes = VL53L0X_ReadMulti(Dev, index, b, 2);
    if(read_bytes == VL53L0X_ERROR_NONE)
    {
        *data = ((uint16_t)b[0] << 8) | b[1];
        return VL53L0X_ERROR_NONE;
    }
    else
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
}

VL53L0X_Error VL53L0X_RdDWord(VL53L0X_DEV Dev, uint8_t index, uint32_t *data)
{
    uint8_t b[4];
    VL53L0X_Error read_bytes = VL53L0X_ReadMulti(Dev, index, b, 4);
    if(read_bytes == VL53L0X_ERROR_NONE)
    {
        *data = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | b[3];
        return VL53L0X_ERROR_NONE;
    }
    else
    {
        return VL53L0X_ERROR_CONTROL_INTERFACE;
    }
}

VL53L0X_Error VL53L0X_UpdateByte(VL53L0X_DEV Dev, uint8_t index, uint8_t AndData, uint8_t OrData)
{
    uint8_t byte;
    VL53L0X_Error read = VL53L0X_RdByte(Dev, index, &byte);
    if(read != VL53L0X_ERROR_NONE)
    {
        return read;
    }
    else
    {
        return VL53L0X_WrByte(Dev, index, (byte & AndData) | OrData);
    }
    
}

VL53L0X_Error VL53L0X_PollingDelay(VL53L0X_DEV Dev)
{
    HAL_Delay(1);
    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_LockSequenceAccess(VL53L0X_DEV Dev)
{
    return VL53L0X_ERROR_NONE;
}

VL53L0X_Error VL53L0X_UnlockSequenceAccess(VL53L0X_DEV Dev)
{
    return VL53L0X_ERROR_NONE;
}