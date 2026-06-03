#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

// --- Adress och registerkonstanter (från databladet) ---

#define MPU6050_ADDR         0x68   // AD0 = LOW
#define MPU6050_PWR_MGMT_1   0x6B   // Power management register
#define MPU6050_ACCEL_XOUT_H 0x3B   // Startadress för accelerometerdata (X_H)

// --- Strukt för att lagra acceleration ---
typedef struct {
    int16_t z;
    int16_t y;
    int16_t x;
} accel_data_t;

// --- Funktionsdeklarationer ---
// Initierar MPU6050 (väcker sensorn, sätter sampling osv.)
void initMPU6050(void);

// Läser acceleration (x, y, z)
void readAcceleration(accel_data_t *data);

#endif

