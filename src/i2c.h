#ifndef I2C_UTILS_H
#define I2C_UTILS_H

#include <stdint.h>

// Initierar I2C-bussen
void initI2C(int sdapin, int sclpin);

// Skriver ett byte till ett register
void writeI2C(uint8_t address, uint8_t reg, uint8_t data);

// Läser 'len' antal bytes från ett register
void readI2C(uint8_t address, uint8_t reg, uint8_t *buffer, int len);

#endif
