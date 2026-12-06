#include "bus_status.h"

Bus_status_t convert_status(HAL_StatusTypeDef hal_status)
{
    switch (hal_status)
    {
    case HAL_OK:        return Bus_status_t::OK;
    case HAL_TIMEOUT:   return Bus_status_t::TIMEOUT;
    case HAL_BUSY:      return Bus_status_t::BUSY;
    case HAL_ERROR:     return Bus_status_t::ERROR;
    default:            return Bus_status_t::ERROR;
    }
}