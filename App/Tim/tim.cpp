#include "tim.h"
#include "stm32f4xx.h"

extern TIM_HandleTypeDef htim1;
extern uint8_t tim_flag;
tim tim_1(htim1);

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        tim_flag = 1;
    }
}