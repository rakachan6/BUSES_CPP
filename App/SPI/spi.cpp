#include "spi.h"

SPI_bus::SPI_bus(SPI_HandleTypeDef& spi_bus) : spi_bus_(spi_bus) {};

Bus_status_t SPI_bus::transmit_it(const uint8_t* data, const uint16_t len)
{
    if (!is_bus_free())
        return Bus_status_t::BUSY;

    return convert_status(
        HAL_SPI_Transmit_IT(&spi_bus_, data, len));
}

Bus_status_t SPI_bus::receive_it(uint8_t* data, const uint16_t len)
{
    if (!is_bus_free())
        return Bus_status_t::BUSY;

    return convert_status(
        HAL_SPI_Receive_IT(&spi_bus_, data, len));
}

Bus_status_t SPI_bus::transmit_receive_it(const uint8_t* tx_data, uint8_t* rx_data, const uint16_t len)
{
    if (!is_bus_free())
        return Bus_status_t::BUSY;

    return convert_status(
        HAL_SPI_TransmitReceive_IT(&spi_bus_, tx_data, rx_data, len));
}

Bus_status_t SPI_bus::transmit_poll(const uint8_t* data, const uint16_t len, const uint32_t timeout_ms)
{
    if (!is_bus_free())
        return Bus_status_t::BUSY;

    return convert_status(
        HAL_SPI_Transmit(&spi_bus_, data, len, timeout_ms));
}
Bus_status_t SPI_bus::receive_poll(uint8_t* data, const uint16_t len, const uint32_t timeout_ms)
{
    if (!is_bus_free())
        return Bus_status_t::BUSY;

    return convert_status(
        HAL_SPI_Receive(&spi_bus_, data, len, timeout_ms));
}

Bus_status_t SPI_bus::transmit_receive_poll(const uint8_t* tx_data, uint8_t* rx_data,
                                   const uint16_t len, const uint32_t timeout_ms)
{
    if (!is_bus_free())
        return Bus_status_t::BUSY;

    return convert_status(
        HAL_SPI_TransmitReceive(&spi_bus_, tx_data, rx_data, len, timeout_ms));
}

bool SPI_bus::is_bus_free() const
{
    return HAL_SPI_GetState(&spi_bus_) == HAL_SPI_STATE_READY;
}

cs_select_guard::cs_select_guard(GPIO_TypeDef& cs_gpio, uint16_t cs_pin) :
            cs_gpio_(cs_gpio), cs_pin_(cs_pin)
{
    HAL_GPIO_WritePin(&cs_gpio_, cs_pin_, GPIO_PIN_RESET);
}
cs_select_guard::~cs_select_guard()
{
    HAL_GPIO_WritePin(&cs_gpio_, cs_pin_, GPIO_PIN_SET);
}