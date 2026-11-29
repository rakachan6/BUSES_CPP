#ifndef BUSES_CPP_BME_280_REG_H
#define BUSES_CPP_BME_280_REG_H
#include "cstdint"

constexpr uint8_t   BME280_7BIT_ADDR = 0x67;

constexpr uint8_t   T1_ADDR = 0x88;
constexpr uint8_t   T2_ADDR = 0x8A;
constexpr uint8_t   T3_ADDR = 0x8C;
constexpr uint8_t   P1_ADDR = 0x8E;
constexpr uint8_t   P2_ADDR = 0x90;
constexpr uint8_t   P3_ADDR = 0x92;
constexpr uint8_t   P4_ADDR = 0x94;
constexpr uint8_t   P5_ADDR = 0x96;
constexpr uint8_t   P6_ADDR = 0x98;
constexpr uint8_t   P7_ADDR = 0x9A;
constexpr uint8_t   P8_ADDR = 0x9C;
constexpr uint8_t   P9_ADDR = 0x9E;
constexpr uint8_t   H1_ADDR = 0xA1;
constexpr uint8_t   H2_ADDR = 0xE1;
constexpr uint8_t   H3_ADDR = 0xE3;
constexpr uint8_t   H4_ADDR = 0xE4;
constexpr uint8_t   H5_ADDR = 0xE5;
constexpr uint8_t   H6_ADDR = 0xE7;

constexpr uint8_t   ID_ADDR             = 0xD0;
constexpr uint8_t   RESET_ADDR          = 0xE0;
constexpr uint8_t   CTRL_HUM_ADDR       = 0xF2;
constexpr uint8_t   STATUS_ADDR         = 0xF3;
constexpr uint8_t   CTRL_MEAS_ADDR      = 0xF4;
constexpr uint8_t   CONFIG_ADDR         = 0xF5;
constexpr uint8_t   PRESSURE_ADDR       = 0xF7;
constexpr uint8_t   TEMPERATURE_ADDR    = 0xFA;
constexpr uint8_t   HUMIDITY_ADDR       = 0xFD;

constexpr uint8_t   ID_VAL          = 0x60;

constexpr uint8_t   RESET_CMD       = 0x00;

constexpr uint8_t   HUM_OSRS_0      = 0x00;
constexpr uint8_t   HUM_OSRS_1      = 0x01;
constexpr uint8_t   HUM_OSRS_2      = 0x02;
constexpr uint8_t   HUM_OSRS_4      = 0x03;
constexpr uint8_t   HUM_OSRS_8      = 0x04;
constexpr uint8_t   HUM_OSRS_16     = 0x05;

constexpr uint8_t   STATUS_IS_MEAS      = (1 << 3);
constexpr uint8_t   STATUS_IS_UPDATE    = (1);

constexpr uint8_t   PRESSURE_OSRS_0     = (0x00 << 2);
constexpr uint8_t   PRESSURE_OSRS_1     = (0x01 << 2);
constexpr uint8_t   PRESSURE_OSRS_2     = (0x02 << 2);
constexpr uint8_t   PRESSURE_OSRS_4     = (0x03 << 2);
constexpr uint8_t   PRESSURE_OSRS_8     = (0x04 << 2);
constexpr uint8_t   PRESSURE_OSRS_16    = (0x05 << 2);

constexpr uint8_t   TEMP_OSRS_0     = (0x00 << 5);
constexpr uint8_t   TEMP_OSRS_1     = (0x01 << 5);
constexpr uint8_t   TEMP_OSRS_2     = (0x02 << 5);
constexpr uint8_t   TEMP_OSRS_4     = (0x03 << 5);
constexpr uint8_t   TEMP_OSRS_8     = (0x04 << 5);
constexpr uint8_t   TEMP_OSRS_16    = (0x05 << 5);

constexpr uint8_t   MODE_SLEEP      = 0x00;
constexpr uint8_t   MODE_FORCED     = 0x01;
constexpr uint8_t   MODE_NORMAL     = 0x03;

constexpr uint8_t   SB_TIME_0_5     = (0x00 << 5);
constexpr uint8_t   SB_TIME_10      = (0x06 << 5);
constexpr uint8_t   SB_TIME_20      = (0x07 << 5);
constexpr uint8_t   SB_TIME_62_5    = (0x01 << 5);
constexpr uint8_t   SB_TIME_125     = (0x02 << 5);
constexpr uint8_t   SB_TIME_250     = (0x03 << 5);
constexpr uint8_t   SB_TIME_500     = (0x04 << 5);
constexpr uint8_t   SB_TIME_1000    = (0x05 << 5);

constexpr uint8_t   IIR_FILTER_0    = (0x00 << 2);
constexpr uint8_t   IIR_FILTER_2    = (0x01 << 2);
constexpr uint8_t   IIR_FILTER_4    = (0x02 << 2);
constexpr uint8_t   IIR_FILTER_8    = (0x03 << 2);
constexpr uint8_t   IIR_FILTER_16   = (0x04 << 2);
#endif //BUSES_CPP_BME_280_REG_H
