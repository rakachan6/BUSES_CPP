#include "app.h"
#include "bme_280.h"
#include "I2C.h"
#include "main.h"
#include "printf.h"

extern I2C_bus i2c_1;
extern tim tim_1;
bme_280<I2C_bus> bme280(i2c_1, BME280_7BIT_ADDR);
volatile uint8_t tim_flag = 0U;

void bme_280_print_error(BME280_Status_t status);

void app_init()
{
    BME280_Status_t status;
    status = bme280.init(HUM_OSRS_16, PRESSURE_OSRS_16, TEMP_OSRS_16,
                MODE_NORMAL, SB_TIME_62_5, IIR_FILTER_0);
    if (status != BME280_Status_t::OK)
    {
        printf("BME 280 initialization fail\n");
        bme_280_print_error(status);
        Error_Handler();
    }
    printf("BME 280 initialization success\n");
    tim_1.start_it();
    bme280.make_meas();
}

void app_while()
{
    static double temp = 0;
    static double press = 0;
    static double hum = 0;
    bme280.make_meas();
    if (tim_flag)
    {
        tim_flag = 0;
        if (bme280.get_temp(temp) == BME280_Status_t::OK)
            printf("%.02lf temperature\n", temp);
        if (bme280.get_press(press) == BME280_Status_t::OK)
            printf("%.02lf pressure\n", press);
        if (bme280.get_hum(hum) == BME280_Status_t::OK)
            printf("%.02lf humidity\n", hum);
    }
}

void bme_280_print_error(BME280_Status_t status)
{
    switch (status)
    {
    case BME280_Status_t::ERROR: printf("Bus error\n"); break;
    case BME280_Status_t::TIMEOUT: printf("Timeout\n"); break;
    case BME280_Status_t::WRONG_ID: printf("Wrong ID\n"); break;
    case BME280_Status_t::BUS_BUSY: printf("Bus busy\n"); break;
    default: printf("Unknown error\n"); break;
    }
}
