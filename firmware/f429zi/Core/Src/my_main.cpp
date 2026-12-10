#include "my_main.h"
#include "main.h"
#include <cstdio>

void my_main(void)
{
    while (1)
    {
        printf("Hallo\r\n");
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
        HAL_Delay(1000);
    }
}




