# ESP32 MPU6050 Step Counter

A university group project in C that samples an MPU6050 accelerometer over I2C and estimates steps using acceleration magnitude and an adaptive threshold. Built for an ESP32 with ESP-IDF and PlatformIO.

## Features

- A sampling task scheduled every 40 ms, corresponding to a nominal 25 Hz.
- A 50-value circular buffer storing acceleration magnitudes.
- A processing task scheduled every two seconds.
- Threshold-based step counting with a minimum interval between detections.
- A button-triggered progress check against a ten-step goal, with LED feedback.

## How it works

```text
MPU6050 -> I2C driver -> sampling task -> circular buffer
                                             |
                                     step-count task
                                             |
                                        step_count
                                             |
                                      button / LED task
```

The processing task computes the mean and standard deviation of buffered magnitudes. Its threshold is `mean + 1.5 * max(standard_deviation, 400)`. Samples above that threshold can increment the counter after a sample-count interval based on 300 ms. The buffer is reset after each analysis.

These parameters describe the implementation, not independently measured accuracy. Readings are raw sensor units, not calibrated acceleration in SI units.

## Hardware configuration

The configured PlatformIO board is `nodemcu-32s`. Source-code pin assignments are:

| Connection | ESP32 pin / setting |
| --- | --- |
| MPU6050 SDA | GPIO 33 |
| MPU6050 SCL | GPIO 32 |
| I2C address | `0x68`, corresponding to AD0 low |
| I2C clock | 100 kHz |
| Progress LED | GPIO 27 |
| Button | GPIO 26, active low with internal pull-up |
| Serial monitor | 115200 baud |

Use a common ground and wiring/power appropriate for your specific sensor module and board. Connect the button between GPIO 26 and ground; use a suitable current-limiting resistor with an external LED.

## Repository structure

```text
src/main.c       FreeRTOS tasks, step detection and GPIO setup
src/buffer.*     Circular buffer implementation
src/i2c.*        I2C initialization and register transactions
src/mpu6050.*    Sensor initialization and acceleration reading
src/CMakeLists.txt
platformio.ini   Board and framework selection
CMakeLists.txt   ESP-IDF project entry point
```

## Build and run

With PlatformIO and an appropriate ESP32 toolchain installed:

```bash
pio run -e nodemcu-32s
pio run -e nodemcu-32s -t upload
pio device monitor -b 115200
```

Set an upload port in your local PlatformIO configuration if automatic detection does not select the correct device. The platform is not version-pinned in the original configuration; full firmware build compatibility has not been verified here.

## Verification

The standalone circular buffer has a host-side test covering empty state, invalid indices, overwrite behavior, chronological reads after wraparound, and reset:

```bash
cc -std=c11 -Wall -Wextra -Werror -Isrc src/buffer.c tests/test_buffer.c -o /tmp/esp32-buffer-test
/tmp/esp32-buffer-test
```

This test exercises only the platform-independent buffer. Firmware compilation, I2C communication, FreeRTOS timing and physical step-count accuracy have not been verified in this environment.

## Known limitations

- The sampling and processing tasks share and reset the buffer without a mutex or another synchronization mechanism. Concurrent access can lose samples or produce inconsistent analysis.
- The 50-sample capacity is approximately two seconds at the nominal rate, leaving little margin for processing delays.
- Runtime I2C transaction results are not checked before sensor bytes are interpreted.
- Sensor scale, measurement accuracy and step-detection accuracy have not been independently established.
- Axis labels in the reader assign the first accelerometer pair to `z` and the last to `x`; magnitude calculation uses all three components, but axis-specific use would need review.

## Project background

Developed collaboratively as a university course project. This portfolio copy preserves the available history from [Allawiq01/esp32-mpu6050-step-counter](https://github.com/Allawiq01/esp32-mpu6050-step-counter), revision `c9a490b`. The history does not represent the complete development process or establish individual component ownership.

See [CREDITS.md](CREDITS.md). No new license is granted by this documentation update.
