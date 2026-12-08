#ifndef BUSES_CPP_W25Q128_H
#define BUSES_CPP_W25Q128_H

#include "spi.h"

enum class W25Q128_Status_t
{
    OK,
    BUSY,
    ERROR,
    TIMEOUT,
    BUS_BUSY,
    WRONG_ID,
    BAD_ADDR
};

class w25q128
{
public:
    w25q128(SPI_bus& spi_bus, GPIO_TypeDef* cs_port, uint16_t cs_pin);
    W25Q128_Status_t write_disable();
    W25Q128_Status_t read_manufacturer_id(uint8_t data[2]);
    W25Q128_Status_t read_jedec_id(uint8_t data[3]);
    W25Q128_Status_t read_data_poll(uint32_t addr, uint8_t *data,
                                    uint32_t len, uint32_t timeout_ms);
    W25Q128_Status_t write_page_no_wrap_up_poll(uint32_t addr, const uint8_t *data,
                                    uint16_t len, uint32_t timeout_ms);
    W25Q128_Status_t read_status_reg1(uint8_t& sr1);
    W25Q128_Status_t sector_erase_4kb(uint32_t addr);
    W25Q128_Status_t block_erase_32kb(uint32_t addr);
    W25Q128_Status_t block_erase_64kb(uint32_t addr);
    W25Q128_Status_t chip_erase();
    W25Q128_Status_t reset();
private:
    W25Q128_Status_t write_enable();
    W25Q128_Status_t wait_ready(uint32_t timeout_ms);
    static W25Q128_Status_t convert_status(Bus_status_t status);

    SPI_bus& spi_bus_;
    GPIO_TypeDef* cs_port_;
    uint16_t cs_pin_;
};

#endif //BUSES_CPP_W25Q128_H
