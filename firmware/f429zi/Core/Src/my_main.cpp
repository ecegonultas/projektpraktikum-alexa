#include "my_main.h"
#include "main.h"
#include "delay.h"
#include <cstdio>

/* void my_main(void)
{
    while (1)
    {
        printf("Hallo\r\n");
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
        HAL_Delay(1000);
    }
}
*/

void my_main(void)
{
    delayInit();

    while (1)
    {
        uint32_t start = HAL_GetTick();
        delay350Microseconds(2000);
        uint32_t elapsed = HAL_GetTick() - start;

        printf("2000 x 350 us = %lu ms (erwartet: 700)\r\n", (unsigned long)elapsed);
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
    }
}




