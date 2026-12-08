#ifndef BUSES_CPP_W25Q128_REG_H
#define BUSES_CPP_W25Q128_REG_H
#include <cstdint>

constexpr uint32_t MEMORY_SIZE =            0x01000000;
constexpr uint16_t PAGE_SIZE =              256U;

constexpr uint8_t WRITE_ENABLE_CMD =        0x06;
constexpr uint8_t WRITE_DISABLE_CMD =       0x04;
constexpr uint8_t MANUFACTURER_ID_CMD =     0x90;
constexpr uint8_t JEDEC_ID_CMD =            0x9F;
constexpr uint8_t READ_DATA_CMD =           0x03;
constexpr uint8_t PAGE_PROGRAM_CMD =        0x02;
constexpr uint8_t SECTOR_ERASE_4KB_CMD =    0x20;
constexpr uint8_t BLOCK_ERASE_32KB_CMD =    0x52;
constexpr uint8_t BLOCK_ERASE_64KB_CMD =    0xD8;
constexpr uint8_t CHIP_ERASE_CMD =          0x60;
constexpr uint8_t ENABLE_RESET_CMD =        0x66;
constexpr uint8_t RESET_CMD =               0x99;
constexpr uint8_t READ_STATUS_REG1_CMD =    0x05;

constexpr uint8_t PAGE_PROGRAM_TIMEOUT_MS = 3;
constexpr uint16_t SECTOR_ERASE_TIMEOUT_MS = 400;
constexpr uint16_t BLOCK_ERASE_32KB_TIMEOUT_MS = 1600;
constexpr uint16_t BLOCK_ERASE_64KB_TIMEOUT_MS = 2000;
constexpr uint32_t CHIP_ERASE_TIMEOUT_MS = 200000; //200 seconds

#endif //BUSES_CPP_W25Q128_REG_H
