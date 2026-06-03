#include "i2c.h"
#include <driver/i2c.h>
#include "esp_err.h"

#define I2C_PORT I2C_NUM_0


void initI2C(int sdapin, int sclpin){
    i2c_config_t conf = { 0 };
    conf.mode = I2C_MODE_MASTER;
    conf.sda_io_num = sdapin;              // SDA-pin
    conf.scl_io_num = sclpin;              // SCL-pin
    conf.sda_pullup_en = GPIO_PULLUP_ENABLE; // Aktivera pull-up på SDA
    conf.scl_pullup_en = GPIO_PULLUP_ENABLE; // Aktivera pull-up på SCL
    conf.master.clk_speed = 100000;          // Standard mode (100 Kbit/s)
    conf.clk_flags = 0; // Ingen särskild flagga

    esp_err_t res = i2c_param_config(I2C_NUM_0, &conf);
    ESP_ERROR_CHECK(res);
    // install driver, no buffers needed in master mode nor special interrupts config
    res = i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);
    ESP_ERROR_CHECK(res);


}

void writeI2C(uint8_t address, uint8_t reg, uint8_t data)
{
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (address << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, reg, true);
    i2c_master_write_byte(cmd, data, true);
    i2c_master_stop(cmd);
    i2c_master_cmd_begin(I2C_PORT, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);
}

void readI2C(uint8_t address, uint8_t reg, uint8_t *buffer, int len)
{
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (address << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, reg, true);
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (address << 1) | I2C_MASTER_READ, true);
    i2c_master_read(cmd, buffer, len, I2C_MASTER_LAST_NACK);
    i2c_master_stop(cmd);
    i2c_master_cmd_begin(I2C_PORT, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);
}