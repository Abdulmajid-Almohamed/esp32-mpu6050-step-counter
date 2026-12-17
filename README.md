# ESP32 MPU6050 Step Counter

A step-counter prototype built as a university group project. It reads an MPU6050 accelerometer over I2C and uses changes in acceleration to estimate steps. The code is written in C for ESP32, using ESP-IDF and PlatformIO.

## How it works

```text
MPU6050 -> sampling task -> circular buffer -> step detection
                                                   |
                                            button and LED
```

A FreeRTOS task reads the sensor every 40 ms, giving a target sampling rate of 25 Hz. It calculates the acceleration magnitude and stores it in a 50-sample circular buffer.

Every two seconds, another task calculates the mean and standard deviation of the buffered readings. It uses `mean + 1.5 * max(standard_deviation, 400)` as the step threshold, with a sample-count interval based on 300 ms between detections. The buffer is then cleared for the next batch.

Pressing the button checks whether the count has reached ten steps. The LED lights when the goal has been reached.

## Hardware

The PlatformIO configuration uses the `nodemcu-32s` board.

| Connection | Setting |
| --- | --- |
| MPU6050 SDA | GPIO 33 |
| MPU6050 SCL | GPIO 32 |
| I2C address | `0x68` with AD0 low |
| I2C speed | 100 kHz |
| LED | GPIO 27 |
| Button | GPIO 26, active low with internal pull-up |
| Serial monitor | 115200 baud |

Connect the button between GPIO 26 and ground. Use a current-limiting resistor with an external LED, and check the power requirements of your sensor module. The sensor and ESP32 need a common ground.

## Project structure

```text
src/main.c       Tasks, step detection and GPIO setup
src/buffer.*     Circular buffer
src/i2c.*        I2C setup and register access
src/mpu6050.*    Sensor setup and readings
platformio.ini   Board and framework settings
CMakeLists.txt   ESP-IDF project setup
```

## Build and run

With PlatformIO and the ESP32 toolchain installed:

```bash
pio run -e nodemcu-32s
pio run -e nodemcu-32s -t upload
pio device monitor -b 115200
```

Set an upload port in your local configuration if automatic detection selects the wrong device. The original configuration does not pin the PlatformIO platform version.

## Testing

The circular buffer can be tested on a computer without an ESP32:

```bash
cc -std=c11 -Wall -Wextra -Werror -Isrc src/buffer.c tests/test_buffer.c -o /tmp/esp32-buffer-test
/tmp/esp32-buffer-test
```

This test passes and covers an empty buffer, invalid indices, overwrite behavior, read order after wraparound and reset. The full firmware build, sensor communication and step-count accuracy still need to be checked on the target hardware.

## Remaining work

The sampling and processing tasks access the same buffer without a mutex. Clearing it while sampling is active can lose readings or give inconsistent results. At 25 Hz, the buffer holds about two seconds of data, so processing delays can also overwrite older samples.

I2C transaction errors are not checked before the readings are used. The step thresholds need calibration and accuracy testing. Values are raw sensor units, and the reader's X and Z labels are swapped; the magnitude calculation uses all three axes.

## Background

This was a group project at university. The code was originally uploaded to [Allawiq01/esp32-mpu6050-step-counter](https://github.com/Allawiq01/esp32-mpu6050-step-counter). The original commits have been kept, though they do not show the full development process.

See [CREDITS.md](CREDITS.md) for source details.
