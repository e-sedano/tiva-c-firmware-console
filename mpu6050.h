#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

typedef enum
{
    MPU_INITIALIZING = 0,
    MPU_RUNNING,
    MPU_RECOVERY
} MPUState;

extern volatile uint8_t mpuInitStatus;

typedef struct
{
    int16_t accelX;
    int16_t accelY;
    int16_t accelZ;

    int16_t gyroX;
    int16_t gyroY;
    int16_t gyroZ;

} MPU6050_Data_t;

uint8_t MPU6050_Init(void);
uint8_t MPU6050_Read(MPU6050_Data_t *data);

void MPU6050_Update(void);
uint8_t MPU6050_GetData(MPU6050_Data_t *data);

#endif
