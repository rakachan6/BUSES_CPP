#ifndef BUSES_CPP_BME_280_TPP
#define BUSES_CPP_BME_280_TPP
#include "bme_280.h"
#include "bme_280_reg.h"

#define TEMP_MEAS_BIT   (1 << 0)
#define PRESS_MEAS_BIT  (1 << 1)
#define HUM_MEAS_BIT    (1 << 2)
#define FORCED_MODE_BIT (1 << 6)
#define MEAS_OCCURED    (1 << 7)


inline int16_t decode_signed12(uint16_t raw)
{
    int32_t value = raw;

    if (value >= 0x0800)
        value -= 0x1000;

    return static_cast<int16_t>(value);
}

template <typename bus_t>
bme_280<bus_t>::bme_280(bus_t& bus, uint16_t bme_addr_7bit) : bus_(bus), bme_addr_7bit_(bme_addr_7bit) {}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::init(const uint8_t hum_osrs, const uint8_t press_osrs,
                                    const uint8_t temp_osrs, const uint8_t mode,
                                    const uint8_t sb_time, const uint8_t iir_filter)
{
    BME280_Status_t status;

    status = check_id();
    if (status != BME280_Status_t::OK)
        return status;

    status = is_update();
    if (status != BME280_Status_t::OK)
        return status;

    status = read_calibration();
    if (status != BME280_Status_t::OK)
        return status;

    status = config(hum_osrs, press_osrs, temp_osrs,
                    mode, sb_time, iir_filter);

    return status;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::reset()
{
    Bus_status_t status;
    uint8_t reset_cmd = RESET_CMD;
    status = bus_.mem_write_poll(bme_addr_7bit_, RESET_ADDR, &reset_cmd, 1U, 10U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    measure_flag_ = 0;
    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::get_temp(double& temp_celc)
{
    if (!(measure_flag_ & TEMP_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;
    if (!(measure_flag_ & MEAS_OCCURED))
        return BME280_Status_t::NO_SAMPLE;

    temp_celc = last_temp_;

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::get_press(double& press_hPa)
{
    if (!(measure_flag_ & PRESS_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;
    if (!(measure_flag_ & MEAS_OCCURED))
        return BME280_Status_t::NO_SAMPLE;

    press_hPa = last_press_;

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::get_hum(double& hum_proc)
{
    if (!(measure_flag_ & HUM_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;
    if (!(measure_flag_ & MEAS_OCCURED))
        return BME280_Status_t::NO_SAMPLE;

    hum_proc = last_hum_;

    return BME280_Status_t::OK;
}

template<typename bus_t>
BME280_Status_t bme_280<bus_t>::make_meas()
{
    //to correct obtain t_fine value
    if (!(measure_flag_ & TEMP_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;

    if (measure_flag_ & FORCED_MODE_BIT)
        return forced_mode_meas();

    BME280_Status_t status;
    status = is_meas();
    if (status != BME280_Status_t::OK)
        return status;

    status = read_burst(raw_data_);
    if (status != BME280_Status_t::OK)
        return status;

    //update t_fine value
    update_temp();
    update_press();
    update_hum();

    measure_flag_ |= MEAS_OCCURED;

    return status;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::read_burst(uint8_t (&data)[8])
{
    Bus_status_t status;
    status = bus_.mem_read_poll(bme_addr_7bit_, PRESSURE_ADDR, data, 8U, 100U);

    return convert_status(status);
}
//inconsistent
template <typename bus_t>
BME280_Status_t bme_280<bus_t>::update_temp()
{
    if (!(measure_flag_ & TEMP_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;

    const int32_t adc_temp =
        (static_cast<int32_t>(raw_data_[3] << 12)) |
        (static_cast<int32_t>(raw_data_[4] << 4)) |
        (static_cast<int32_t>(raw_data_[5] >> 4));
    last_temp_ = compensate_temp(adc_temp) / 100.0;

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::update_press()
{
    if (!(measure_flag_ & PRESS_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;

    const int32_t adc_press =
        (static_cast<int32_t>(raw_data_[0] << 12)) |
        (static_cast<int32_t>(raw_data_[1] << 4)) |
        (static_cast<int32_t>(raw_data_[2] >> 4));
    last_press_ = compensate_press(adc_press) / 100.0;

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::update_hum()
{
    if (!(measure_flag_ & HUM_MEAS_BIT))
        return BME280_Status_t::NOT_MEAS;

    const int32_t adc_hum =
        (static_cast<int32_t>(raw_data_[6] << 8)) |
        (static_cast<int32_t>(raw_data_[7]));

    last_hum_ = compensate_hum(adc_hum) / 1024.0;

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::is_meas()
{
    Bus_status_t status;
    uint8_t data;
    status = bus_.mem_read_poll(bme_addr_7bit_, STATUS_ADDR, &data, 1U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    return (data & STATUS_IS_MEAS)? BME280_Status_t::MEASURING : BME280_Status_t::OK;
}

template<typename bus_t>
BME280_Status_t bme_280<bus_t>::is_update()
{
    Bus_status_t status;
    uint8_t data;
    status = bus_.mem_read_poll(bme_addr_7bit_, STATUS_ADDR, &data, 1U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    return (data & STATUS_IS_UPDATE)? BME280_Status_t::UPDATING : BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::convert_status(Bus_status_t bus_status)
{
    switch (bus_status)
    {
    case Bus_status_t::OK:      return BME280_Status_t::OK;
    case Bus_status_t::ERROR:   return BME280_Status_t::ERROR;
    case Bus_status_t::TIMEOUT: return BME280_Status_t::TIMEOUT;
    case Bus_status_t::BUSY:    return BME280_Status_t::BUS_BUSY;

    default: return BME280_Status_t::ERROR;
    }
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::check_id()
{
    Bus_status_t status;
    uint8_t received_id;

    status = bus_.mem_read_poll(bme_addr_7bit_, ID_ADDR, &received_id, 1U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    if (received_id != ID_VAL)
        return BME280_Status_t::WRONG_ID;

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::config(const uint8_t hum_osrs, const uint8_t press_osrs,
                        const uint8_t temp_osrs, const uint8_t mode,
                        const uint8_t sb_time, const uint8_t iir_filter)
{
    uint8_t init_data[] = {
        CONFIG_ADDR, static_cast<uint8_t>(sb_time | iir_filter),
        CTRL_HUM_ADDR, hum_osrs,
        CTRL_MEAS_ADDR, static_cast<uint8_t>(press_osrs | temp_osrs | mode)
    };
    Bus_status_t status;
    status = bus_.transmit_poll(bme_addr_7bit_, init_data, sizeof(init_data), 500U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    measure_flag_ &= ~(MEAS_OCCURED);

    (temp_osrs) ?
        measure_flag_ |= TEMP_MEAS_BIT :
        measure_flag_ &= ~(TEMP_MEAS_BIT);

    (press_osrs) ?
        measure_flag_ |= PRESS_MEAS_BIT :
        measure_flag_ &= ~(PRESS_MEAS_BIT);

    (hum_osrs) ?
        measure_flag_ |= HUM_MEAS_BIT :
        measure_flag_ &= ~(HUM_MEAS_BIT);
    (mode == MODE_FORCED) ?
        measure_flag_ |= FORCED_MODE_BIT :
        measure_flag_ &= ~(FORCED_MODE_BIT);

    return BME280_Status_t::OK;
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::read_calibration()
{
    uint8_t data[26];
    Bus_status_t status;
    status = bus_.mem_read_poll(bme_addr_7bit_, T1_ADDR, data, 26U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    dig_T1 = static_cast<uint16_t>((uint16_t{data[1]} << 8 )| data[0]);
    dig_T2 = static_cast<int16_t>((int16_t{data[3]} << 8) | data[2]);
    dig_T3 = static_cast<int16_t>((int16_t{data[5]} << 8) | data[4]);
    dig_P1 = static_cast<uint16_t>((uint16_t{data[7]} << 8) | data[6]);
    dig_P2 = static_cast<int16_t>((int16_t{data[9]} << 8) | data[8]);
    dig_P3 = static_cast<int16_t>((int16_t{data[11]} << 8) | data[10]);
    dig_P4 = static_cast<int16_t>((int16_t{data[13]} << 8) | data[12]);
    dig_P5 = static_cast<int16_t>((int16_t{data[15]} << 8) | data[14]);
    dig_P6 = static_cast<int16_t>((int16_t{data[17]} << 8) | data[16]);
    dig_P7 = static_cast<int16_t>((int16_t{data[19]} << 8) | data[18]);
    dig_P8 = static_cast<int16_t>((int16_t{data[21]} << 8) | data[20]);
    dig_P9 = static_cast<int16_t>((int16_t{data[23]} << 8) | data[22]);
    dig_H1 = data[25];

    status = bus_.mem_read_poll(bme_addr_7bit_, H2_ADDR, data, 7U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    dig_H2 = static_cast<int16_t>((uint16_t{data[1]} << 8) | data[0]);
    dig_H3 = data[2];

    const uint16_t h4 = (uint16_t{data[3]} << 4) | (data[4] & 0x0FU);
    const uint16_t h5 = (uint16_t{data[5]} << 4) | (data[4] >> 4);

    dig_H4 = decode_signed12(h4);
    dig_H5 = decode_signed12(h5);
    dig_H6 = static_cast<int8_t>(data[6]);

    return BME280_Status_t::OK;
}

template <typename bus_t>
int32_t bme_280<bus_t>::compensate_temp(int32_t adc_temp)
{

    int32_t var1, var2, T;
    var1 = ((((adc_temp>>3) - (static_cast<int32_t>(dig_T1)<<1))) * static_cast<int32_t>(dig_T2)) >> 11;
    var2 = (((((adc_temp>>4) - static_cast<int32_t>(dig_T1)) * ((adc_temp>>4) -
        static_cast<int32_t>(dig_T1))) >> 12) * static_cast<int32_t>(dig_T3)) >> 14;
    t_fine_ = var1 + var2;
    T = (t_fine_ * 5 + 128) >> 8;
    return T;
}

template <typename bus_t>
uint32_t bme_280<bus_t>::compensate_press(int32_t adc_press)
{
    int32_t var1, var2;
    uint32_t p;
    var1 = (t_fine_ >> 1) - static_cast<int32_t>(64000);
    var2 = (((var1 >> 2) * (var1 >> 2)) >> 11 ) * static_cast<int32_t>(dig_P6);
    var2 = var2 + ((var1 * static_cast<int32_t>(dig_P5)) << 1);
    var2 = (var2 >> 2) + (static_cast<int32_t>(dig_P4) << 16);
    var1 = (((dig_P3 * (((var1 >> 2) * (var1 >> 2)) >> 13 )) >> 3) + ((static_cast<int32_t>(dig_P2) *
    var1) >> 1)) >> 18;
    var1 =((((32768 + var1)) * static_cast<int32_t>(dig_P1)) >> 15);
    if (var1 == 0)
    {
        return 0; // avoid exception caused by division by zero
    }
    p = ((static_cast<uint32_t>(static_cast<int32_t>(1048576) - adc_press) - (var2 >> 12))) * 3125;
    if (p < 0x80000000)
    {
        p = (p << 1) / static_cast<uint32_t>(var1);
    }
    else
    {
        p = (p / static_cast<uint32_t>(var1)) * 2;
    }
    var1 = (static_cast<int32_t>(dig_P9) * static_cast<int32_t>(((p >> 3) * (p >> 3)) >> 13)) >> 12;
    var2 = (static_cast<int32_t>(p >> 2) * static_cast<int32_t>(dig_P8)) >> 13;
    p = static_cast<uint32_t>(static_cast<int32_t>(p) + ((var1 + var2 + dig_P7) >> 4));
    return p;
}

template <typename bus_t>
uint32_t bme_280<bus_t>::compensate_hum(int32_t adc_hum)
{
    int32_t v_x1_u32r;
    v_x1_u32r = (t_fine_ - static_cast<int32_t>(76800));
    v_x1_u32r = (((((adc_hum << 14) - (static_cast<int32_t>(dig_H4) << 20) - (static_cast<int32_t>(dig_H5) *
        v_x1_u32r)) + static_cast<int32_t>(16384)) >> 15) * (((((((v_x1_u32r *
        static_cast<int32_t>(dig_H6)) >> 10) * (((v_x1_u32r * static_cast<int32_t>(dig_H3)) >> 11) +
        static_cast<int32_t>(32768))) >> 10) + static_cast<int32_t>(2097152)) * static_cast<int32_t>(dig_H2) +
        8192) >> 14));
    v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) *
        static_cast<int32_t>(dig_H1)) >> 4));
    v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
    v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);

    return static_cast<uint32_t>(v_x1_u32r >> 12);
}

template <typename bus_t>
BME280_Status_t bme_280<bus_t>::forced_mode_meas()
{
    uint8_t ctrl_meas{};
    auto status = bus_.mem_read_poll(
        bme_addr_7bit_, CTRL_MEAS_ADDR, &ctrl_meas, 1U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    ctrl_meas = static_cast<uint8_t>((ctrl_meas & 0xFCU) | MODE_FORCED);

    status = bus_.mem_write_poll(
        bme_addr_7bit_, CTRL_MEAS_ADDR, &ctrl_meas, 1U, 100U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    HAL_Delay(10U); // Только для T/P/H oversampling ×1.
    BME280_Status_t bme_status;
    bme_status = read_burst(raw_data_);
    if (bme_status != BME280_Status_t::OK)
        return bme_status;

    //update t_fine value
    update_temp();
    update_press();
    update_hum();

    measure_flag_ |= MEAS_OCCURED;

    return bme_status;
}


#endif //BUSES_CPP_BME_280_TPP
