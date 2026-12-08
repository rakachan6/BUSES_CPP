# I2C and SPI on STM32 with C++

This project is my practice in writing C++ drivers for I2C and SPI devices
on an STM32 microcontroller.

## Features

- Reads temperature, pressure, and humidity from the BME280 over I2C
  and periodically prints the readings over SWO.
- Includes an SPI driver for the W25Q128 flash chip. Board integration
  and wiring documentation are in progress.

## Hardware

- **Board:** Black Pill (STM32F411CEU6)
- **Sensor:** BME280
- **External flash:** W25Q128

The STM32 core runs at 100 MHz.

## Wiring

### BME280 (I2C)

- SCL → PB6 (I2C1 SCL)
- SDA → PB7 (I2C1 SDA)
- GND → board GND
- VCC → board 3.3 V

### SWO

Connect PB3 (SWO) to the debug probe's SWO input and open the SWO console
during a debug session.

## Building

Requirements: `arm-none-eabi-gcc`, `arm-none-eabi-g++`, CMake 3.22 or later,
and Ninja.

```bash
cmake --preset Release
cmake --build --preset Release
```

## Flashing

Use an ST-LINK probe and STM32CubeProgrammer:

```bash
STM32_Programmer_CLI -c port=SWD -w build/Release/BUSES_CPP.elf -v -rst
```

## Dependencies

[mpaland/printf](https://github.com/mpaland/printf) formats messages for
SWO output. In my test build, replacing Newlib-nano's `printf` reduced
firmware flash usage from 41,508 to 37,232 bytes (10.3%).