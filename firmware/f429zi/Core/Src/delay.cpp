#include "delay.h"
#include "main.h"

extern TIM_HandleTypeDef htim2;

void delayInit()
{
    HAL_TIM_Base_Start(&htim2);
}

void delay350Microseconds(uint32_t n)
{
    const uint32_t ticks = n * 350;
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    while (__HAL_TIM_GET_COUNTER(&htim2) < ticks)
    {
    }
}
