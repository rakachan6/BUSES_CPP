#include "w25q128.h"

#include "w25q128_reg.h"

w25q128::w25q128(SPI_bus& spi_bus, GPIO_TypeDef* cs_port, uint16_t cs_pin) :
    spi_bus_(spi_bus), cs_port_(cs_port), cs_pin_(cs_pin) {}

W25Q128_Status_t w25q128::write_disable()
{
    const uint8_t CMD = WRITE_DISABLE_CMD;
    cs_select_guard selected(*cs_port_, cs_pin_);

    return convert_status(
        spi_bus_.transmit_poll(&CMD, 1U, 10U));
}

W25Q128_Status_t w25q128::read_manufacturer_id(uint8_t data[2])
{
    Bus_status_t status;
    uint8_t cmd[6] = {0};
    cmd[0] = MANUFACTURER_ID_CMD;
    uint8_t received_data[6];
    cs_select_guard selected(*cs_port_, cs_pin_);
    status = spi_bus_.transmit_receive_poll(cmd, received_data, 6U, 50U);
    if (status != Bus_status_t::OK)
        return convert_status(status);
    //described in datasheet
    data[0] = received_data[4];
    data[1] = received_data[5];

    return convert_status(status);
}

W25Q128_Status_t w25q128::read_jedec_id(uint8_t data[3])
{
    Bus_status_t status;
    uint8_t cmd = JEDEC_ID_CMD;
    cs_select_guard selected(*cs_port_, cs_pin_);
    status = spi_bus_.transmit_poll(&cmd, 1U, 50U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    return convert_status(
        spi_bus_.receive_poll(data, 3U, 50U));
}

W25Q128_Status_t w25q128::read_data_poll(uint32_t addr, uint8_t *data,
                                uint32_t len, uint32_t timeout_ms)
{
    if (addr >= MEMORY_SIZE || len > MEMORY_SIZE - addr)
        return W25Q128_Status_t::BAD_ADDR;
    if (len == 0U)
        return W25Q128_Status_t::OK;

    Bus_status_t status;
    uint8_t cmd[4] = {
        READ_DATA_CMD,
        static_cast<uint8_t>((addr >> 16) & 0xFF),
        static_cast<uint8_t>((addr >> 8) & 0xFF),
        static_cast<uint8_t>(addr & 0xFF)};

    cs_select_guard selected(*cs_port_, cs_pin_);
    status = spi_bus_.transmit_poll(cmd, sizeof(cmd), 10U);
    if (status != Bus_status_t::OK)
        return convert_status(status);

    //to read more than UINT16_MAX bytes
    //memory size > UINT16_MAX that receive HAL driver
    while (len > 0U)
    {
        uint16_t size;
        if (len > UINT16_MAX)
            size = UINT16_MAX;
        else
            size = len;
        status = spi_bus_.receive_poll(data, size, timeout_ms);
        if (status != Bus_status_t::OK)
            return convert_status(status);
        data += size;
        len -= size;
    }
    return W25Q128_Status_t::OK;
}

W25Q128_Status_t w25q128::write_page_no_wrap_up_poll(uint32_t addr, const uint8_t *data,
                                uint16_t len, uint32_t timeout_ms)
{
    if (addr >= MEMORY_SIZE)
        return W25Q128_Status_t::BAD_ADDR;
    if ((addr + len) >= MEMORY_SIZE)
        return W25Q128_Status_t::BAD_ADDR;
    if (len > PAGE_SIZE - (addr % PAGE_SIZE))
        return W25Q128_Status_t::BAD_ADDR;

    uint8_t cmd[4] = {
        PAGE_PROGRAM_CMD,
        static_cast<uint8_t>((addr >> 16) & 0xFF),
        static_cast<uint8_t>((addr >> 8) & 0xFF),
        static_cast<uint8_t>(addr & 0xFF)};

    W25Q128_Status_t flash_status;
    flash_status = write_enable();
    if (flash_status != W25Q128_Status_t::OK)
        return flash_status;

    {
        Bus_status_t status;
        cs_select_guard selected(*cs_port_, cs_pin_);
        status = spi_bus_.transmit_poll(cmd, sizeof(cmd), 10U);
        if (status != Bus_status_t::OK)
            return convert_status(status);
        status = spi_bus_.transmit_poll(data, len, timeout_ms);
        if (status != Bus_status_t::OK)
            return convert_status(status);
    }

    return wait_ready(PAGE_PROGRAM_TIMEOUT_MS);
}

W25Q128_Status_t w25q128::read_status_reg1(uint8_t& sr1)
{
    constexpr uint8_t tx[2] = {READ_STATUS_REG1_CMD, 0U};
    uint8_t rx[2];
    Bus_status_t status;

    cs_select_guard selected(*cs_port_, cs_pin_);
    status = spi_bus_.transmit_receive_poll(tx, rx, 2U, 5U);

    if (status == Bus_status_t::OK)
        sr1 = rx[1];

    return convert_status(status);
}

W25Q128_Status_t w25q128::sector_erase_4kb(uint32_t addr)
{
    if (addr >= MEMORY_SIZE)
        return W25Q128_Status_t::BAD_ADDR;

    uint8_t cmd[4] = {
        SECTOR_ERASE_4KB_CMD,
        static_cast<uint8_t>((addr >> 16) & 0xFF),
        static_cast<uint8_t>((addr >> 8) & 0xFF),
        static_cast<uint8_t>(addr & 0xFF)};

    W25Q128_Status_t flash_status;
    flash_status = write_enable();
    if (flash_status != W25Q128_Status_t::OK)
        return flash_status;

    {
        Bus_status_t status;
        cs_select_guard selected(*cs_port_, cs_pin_);
        status = spi_bus_.transmit_poll(cmd, sizeof(cmd), 10U);
        if (status != Bus_status_t::OK)
            return convert_status(status);
    }

    return wait_ready(SECTOR_ERASE_TIMEOUT_MS);
}

W25Q128_Status_t w25q128::block_erase_32kb(uint32_t addr)
{
    if (addr >= MEMORY_SIZE)
        return W25Q128_Status_t::BAD_ADDR;

    uint8_t cmd[4] = {
        BLOCK_ERASE_32KB_CMD,
        static_cast<uint8_t>((addr >> 16) & 0xFF),
        static_cast<uint8_t>((addr >> 8) & 0xFF),
        static_cast<uint8_t>(addr & 0xFF)};

    W25Q128_Status_t flash_status;
    flash_status = write_enable();
    if (flash_status != W25Q128_Status_t::OK)
        return flash_status;

    {
        Bus_status_t status;
        cs_select_guard selected(*cs_port_, cs_pin_);
        status = spi_bus_.transmit_poll(cmd, sizeof(cmd), 10U);
        if (status != Bus_status_t::OK)
            return convert_status(status);
    }

    return wait_ready(BLOCK_ERASE_32KB_TIMEOUT_MS);
}

W25Q128_Status_t w25q128::block_erase_64kb(uint32_t addr)
{
    if (addr >= MEMORY_SIZE)
        return W25Q128_Status_t::BAD_ADDR;

    uint8_t cmd[4] = {
        BLOCK_ERASE_64KB_CMD,
        static_cast<uint8_t>((addr >> 16) & 0xFF),
        static_cast<uint8_t>((addr >> 8) & 0xFF),
        static_cast<uint8_t>(addr & 0xFF)};

    W25Q128_Status_t flash_status;
    flash_status = write_enable();
    if (flash_status != W25Q128_Status_t::OK)
        return flash_status;

    {
        Bus_status_t status;
        cs_select_guard selected(*cs_port_, cs_pin_);
        status = spi_bus_.transmit_poll(cmd, sizeof(cmd), 10U);
        if (status != Bus_status_t::OK)
            return convert_status(status);
    }

    return wait_ready(BLOCK_ERASE_64KB_TIMEOUT_MS);
}

W25Q128_Status_t w25q128::chip_erase()
{
    const uint8_t CMD = CHIP_ERASE_CMD;
    W25Q128_Status_t flash_status;
    flash_status = write_enable();
    if (flash_status != W25Q128_Status_t::OK)
        return flash_status;

    {
        Bus_status_t status;
        cs_select_guard selected(*cs_port_, cs_pin_);
        status = spi_bus_.transmit_poll(&CMD, sizeof(CMD), 10U);
        if (status != Bus_status_t::OK)
            return convert_status(status);
    }

    return wait_ready(CHIP_ERASE_TIMEOUT_MS);
}

W25Q128_Status_t w25q128::reset()
{
    uint8_t cmd = ENABLE_RESET_CMD;

    Bus_status_t status;
    {
        cs_select_guard selected(*cs_port_, cs_pin_);
        status = spi_bus_.transmit_poll(&cmd, sizeof(cmd), 10U);
        if (status != Bus_status_t::OK)
            return convert_status(status);
    }

    cmd = RESET_CMD;
    cs_select_guard selected(*cs_port_, cs_pin_);
    return convert_status(
        spi_bus_.transmit_poll(&cmd, sizeof(cmd), 10U));
}

W25Q128_Status_t w25q128::write_enable()
{
    const uint8_t CMD = WRITE_ENABLE_CMD;
    cs_select_guard selected(*cs_port_, cs_pin_);

    return convert_status(
        spi_bus_.transmit_poll(&CMD, 1U, 10U));
}

W25Q128_Status_t w25q128::wait_ready(uint32_t timeout_ms)
{
    constexpr uint8_t BUSY_MASK = 0x01;
    const uint32_t start_time = HAL_GetTick();

    while (true)
    {
        uint8_t sr1;
        W25Q128_Status_t status;
        status = read_status_reg1(sr1);

        if (status != W25Q128_Status_t::OK)
            return status;
        if ((sr1 & BUSY_MASK) == 0U)
            return W25Q128_Status_t::OK;
        if (HAL_GetTick() - start_time > timeout_ms)
            return W25Q128_Status_t::TIMEOUT;
        HAL_Delay(1);
    }
}

W25Q128_Status_t w25q128::convert_status(Bus_status_t status)
{
    switch (status)
    {
    case Bus_status_t::OK: return W25Q128_Status_t::OK;
    case Bus_status_t::BUSY: return W25Q128_Status_t::BUSY;
    case Bus_status_t::ERROR: return W25Q128_Status_t::ERROR;
    case Bus_status_t::TIMEOUT: return W25Q128_Status_t::TIMEOUT;
    default: return W25Q128_Status_t::ERROR;
    }
}