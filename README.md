# ESP32 MPU6050 Step Counter

An ESP32 project that reads acceleration data from an MPU6050 sensor over I2C and processes the sampled values to detect steps. The project uses a circular buffer to store recent sensor readings and FreeRTOS tasks to separate sampling, processing, and button handling.

## Features

- Reads accelerometer data from an MPU6050 sensor
- Uses I2C communication on ESP32
- Stores sampled acceleration values in a circular buffer
- Processes sensor data to estimate step count
- Uses FreeRTOS tasks for sampling and processing
- LED indicator for step goal feedback
- Button input for checking progress

## Tech Stack

- C
- ESP32
- ESP-IDF
- PlatformIO
- I2C
- MPU6050
- FreeRTOS
- GPIO

## Key Concepts

- Sensor integration
- I2C communication
- Circular buffers
- Periodic sampling
- Task-based embedded programming
- Basic signal processing for step detection

## Project Structure

```text
src/
  buffer.c
  buffer.h
  i2c.c
  i2c.h
  main.c
  mpu6050.c
  mpu6050.h

platformio.ini
CMakeLists.txt
```
## How It Works
The MPU6050 accelerometer is initialized over I2C. The program periodically reads acceleration values and stores them in a circular buffer. A separate processing task analyzes recent samples to estimate steps, while button and LED logic provides simple user feedback.

Status
Educational embedded systems project focused on sensor reading, buffering, and task-based processing on ESP32.
