#ifndef BUSES_CPP_BUS_STATUS_H
#define BUSES_CPP_BUS_STATUS_H

#include "stm32f4xx.h"

enum class Bus_status_t
{
    OK,
    TIMEOUT,
    BUSY,
    FREE,
    ERROR,
    Recovery
};

Bus_status_t convert_status(HAL_StatusTypeDef hal_status);

#endif //BUSES_CPP_BUS_STATUS_H
