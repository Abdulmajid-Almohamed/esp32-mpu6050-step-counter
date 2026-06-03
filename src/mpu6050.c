#include "mpu6050.h"
#include "i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

void initMPU6050(void)
{
    writeI2C(MPU6050_ADDR, MPU6050_PWR_MGMT_1, 0x00);
    vTaskDelay(pdMS_TO_TICKS(100));
    printf("MPU6050 initialiserad och vaken.\n");
}

void readAcceleration(accel_data_t *data)
{
    uint8_t buffer[6];
    readI2C(MPU6050_ADDR, MPU6050_ACCEL_XOUT_H, buffer, 6);
    data->z = (buffer[0] << 8) | buffer[1];
    data->y = (buffer[2] << 8) | buffer[3];
    data->x = (buffer[4] << 8) | buffer[5];
}
