#include <stdint.h>
#include "mpu6050.h"
#include "i2c.h"

#define MPU6050_ADDR        0x68U
#define MPU6050_WHO_AM_I    0x75U
#define MPU6050_PWR_MGMT_1  0x6BU
#define MPU6050_ACCEL_X_H   0x3BU

static MPU6050_Data_t latestData;

#define MPU_RETRY_TICKS 10U
#define MPU_MAX_FAILURES 3U

volatile uint8_t mpuState = MPU_INITIALIZING;
volatile uint8_t mpuInitStatus = 1U;
volatile uint32_t mpuInitErrorCount = 0U;
volatile uint32_t mpuRecoveryCount = 0U;
static uint8_t retryTicks = 0U;
static uint8_t consecutiveFailures = 0U;
static uint8_t dataValid = 0U;

volatile uint8_t mpuReadStatus = 1U;
volatile uint32_t mpuSampleCount = 0U;
volatile uint32_t mpuErrorCount = 0U;

static int16_t MPU6050_Combine(uint8_t high, uint8_t low)
{
    uint16_t value = ((uint16_t)high << 8) | low;

    if(value >= 0x8000U)
    {
        return (int16_t)((int32_t)value - 65536);
    }

    return (int16_t)value;
}

uint8_t MPU6050_Init(void)
{
    uint8_t sensorID = 0U;

    dataValid = 0U;

    mpuReadStatus = 1U;

    /* Verify sensor identity */
    if(I2C_ReadRegister(MPU6050_ADDR,
                        MPU6050_WHO_AM_I,
                        &sensorID) != 0U)
    {
        return 1U;
    }

    if(sensorID != 0x68U)
    {
        return 1U;
    }

    /* Wake up sensor */
    if(I2C_WriteRegister(MPU6050_ADDR,
                         MPU6050_PWR_MGMT_1,
                         0x00U) != 0U)
    {
        return 1U;
    }


    return 0U;
}

uint8_t MPU6050_Read(MPU6050_Data_t *data)
{
    uint8_t buffer[14];

    if(data == 0)
    {
        return 1U;
    }

    /* Read all sensor registers */
    if(I2C_ReadRegisters(MPU6050_ADDR,
                         MPU6050_ACCEL_X_H,
                         buffer,
                         14U) != 0U)
    {
        return 1U;
    }

    /* Acceleration */
    data->accelX = MPU6050_Combine(buffer[0], buffer[1]);
    data->accelY = MPU6050_Combine(buffer[2], buffer[3]);
    data->accelZ = MPU6050_Combine(buffer[4], buffer[5]);

    /* Gyroscope */
    data->gyroX = MPU6050_Combine(buffer[8], buffer[9]);
    data->gyroY = MPU6050_Combine(buffer[10], buffer[11]);
    data->gyroZ = MPU6050_Combine(buffer[12], buffer[13]);

    return 0U;
}

void MPU6050_Update(void)
{
    switch(mpuState)
    {
        case MPU_INITIALIZING:
            mpuInitStatus = MPU6050_Init();
            if(mpuInitStatus == 0U)
            {
                consecutiveFailures = 0U;
                mpuState = MPU_RUNNING;
            }
            else
            {
                mpuInitErrorCount++;
                retryTicks = 0U;
                mpuState = MPU_RECOVERY;
            }
            break;

        case MPU_RUNNING:
            mpuReadStatus = MPU6050_Read(&latestData);
            if(mpuReadStatus == 0U)
            {
                dataValid = 1U;
                consecutiveFailures = 0U;
                mpuSampleCount++;
            }
            else
            {
                dataValid = 0U;
                mpuErrorCount++;
                if(++consecutiveFailures >= MPU_MAX_FAILURES)
                {
                    retryTicks = 0U;
                    mpuInitStatus = 1U;
                    mpuState = MPU_RECOVERY;
                }
            }
            break;

        case MPU_RECOVERY:
            if(++retryTicks >= MPU_RETRY_TICKS)
            {
                mpuRecoveryCount++;
                I2C_Recover();
                mpuState = MPU_INITIALIZING;
            }
            break;

        default:
            dataValid = 0U;
            mpuState = MPU_INITIALIZING;
            break;
    }
}

uint8_t MPU6050_GetData(MPU6050_Data_t *data)
{
    if((data == 0) || (dataValid == 0U))
    {
        return 1U;
    }

    /* Copy latest valid measurements */
    *data = latestData;

    return 0U;
}