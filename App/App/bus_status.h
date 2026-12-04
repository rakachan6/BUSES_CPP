#ifndef BUSES_CPP_BUS_STATUS_H
#define BUSES_CPP_BUS_STATUS_H

enum class Bus_status_t
{
    OK,
    TIMEOUT,
    BUSY,
    FREE,
    ERROR,
    Recovery
};

#endif //BUSES_CPP_BUS_STATUS_H
