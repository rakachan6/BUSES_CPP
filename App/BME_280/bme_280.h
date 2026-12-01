#ifndef BUSES_CPP_BME_280_H
#define BUSES_CPP_BME_280_H
#include "I2C.h"

enum class BME280_Status_t
{
    OK,
    ERROR,
    TIMEOUT,
    BUS_BUSY,
    WRONG_ID,
    UPDATING,
    MEASURING,
    NOT_MEAS,
    NO_SAMPLE
};

template<typename bus_t>
class bme_280
{
public:
    bme_280(bus_t& bus, uint16_t bme_addr_7bit);

    BME280_Status_t init(uint8_t hum_osrs, uint8_t press_osrs,
                            uint8_t temp_osrs, uint8_t mode,
                            uint8_t sb_time, uint8_t iir_filter);
    BME280_Status_t reset();
    BME280_Status_t get_temp(double& temp_celc);
    BME280_Status_t get_press(double& press_hPa);
    BME280_Status_t get_hum(double& hum_proc);
    BME280_Status_t make_meas();
    BME280_Status_t is_meas();
    BME280_Status_t is_update();
private:
    static BME280_Status_t convert_status(Bus_status_t bus_status);
    BME280_Status_t check_id();
    BME280_Status_t config(uint8_t hum_osrs, uint8_t press_osrs,
                            uint8_t temp_osrs, uint8_t mode,
                            uint8_t sb_time, uint8_t iir_filter);
    BME280_Status_t read_timm_param();
    BME280_Status_t read_burst(uint8_t (&data)[8]);
    BME280_Status_t read_temp(uint8_t (&temp)[3]);
    BME280_Status_t read_press(uint8_t (&press)[3]);
    BME280_Status_t read_hum(uint8_t (&hum)[2]);
    BME280_Status_t update_temp();
    BME280_Status_t update_press();
    BME280_Status_t update_hum();
    int32_t compensate_temp(int32_t adc_temp);
    uint32_t compensate_press(int32_t adc_press);
    uint32_t compensate_hum(int32_t adc_hum);

    double last_temp_ = 0;
    double last_press_ = 0;
    double last_hum_ = 0;
    bus_t& bus_;
    uint16_t bme_addr_7bit_;
    uint8_t raw_data_[8] ={0};
    int32_t t_fine_ = 0;
    uint8_t measure_flag_ = 0;

    uint16_t    dig_T1 = 0;
    int16_t     dig_T2 = 0;
    int16_t     dig_T3 = 0;
    uint16_t    dig_P1 = 0;
    int16_t     dig_P2 = 0;
    int16_t     dig_P3 = 0;
    int16_t     dig_P4 = 0;
    int16_t     dig_P5 = 0;
    int16_t     dig_P6 = 0;
    int16_t     dig_P7 = 0;
    int16_t     dig_P8 = 0;
    int16_t     dig_P9 = 0;
    uint8_t     dig_H1 = 0;
    int16_t     dig_H2 = 0;
    uint8_t     dig_H3 = 0;
    int16_t     dig_H4 = 0;
    int16_t     dig_H5 = 0;
    int8_t      dig_H6 = 0;
};

#include "bme_280.tpp"
#endif //BUSES_CPP_BME_280_H
