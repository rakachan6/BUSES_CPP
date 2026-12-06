#ifndef BUSES_CPP_SPI_H
#define BUSES_CPP_SPI_H

#include "stm32f4xx.h"
#include  "bus_status.h"

class SPI_bus
{
public:
    SPI_bus(SPI_HandleTypeDef& bus);
    Bus_status_t transmit_it(const uint8_t* data, uint16_t len);
    Bus_status_t receive_it(uint8_t* data, uint16_t len);
    Bus_status_t transmit_receive_it(const uint8_t* tx_data, uint8_t* rx_data, uint16_t len);
    Bus_status_t transmit_poll(const uint8_t* data, uint16_t len, uint32_t timeout_ms);
    Bus_status_t receive_poll(uint8_t* data, uint16_t len, uint32_t timeout_ms);
    Bus_status_t transmit_receive_poll(const uint8_t* tx_data, uint8_t* rx_data,
                                        uint16_t len, uint32_t timeout_ms);
    bool is_bus_free() const;

private:
    SPI_HandleTypeDef& spi_bus_;
};

#endif //BUSES_CPP_SPI_H
