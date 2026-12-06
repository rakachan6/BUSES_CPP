#include "swo.h"
#include "stm32f4xx.h"

void _putchar(char character)
{
        ITM_SendChar((uint32_t)character);
}