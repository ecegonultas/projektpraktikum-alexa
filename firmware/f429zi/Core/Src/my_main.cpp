#include "my_main.h"
#include "main.h"
#include "delay.h"
#include "radio_socket.h"
#include "microphone.h"
#include "led_bar.h"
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

/* void my_main(void)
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
*/

/* void my_main(void)
{
    delayInit();

    while (1)
    {
        printf("AN\r\n");
        socketOn();
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        HAL_Delay(3000);

        printf("AUS\r\n");
        socketOff();
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
        HAL_Delay(3000);
    }
}
*/

/*void my_main(void)
{
    delayInit();

 while (1)
    {
        HAL_GPIO_WritePin(RF_SEND_GPIO_Port, RF_SEND_Pin, GPIO_PIN_SET);
        printf("PF13 SET   -> LED an\r\n");
        HAL_Delay(2000);

        HAL_GPIO_WritePin(RF_SEND_GPIO_Port, RF_SEND_Pin, GPIO_PIN_RESET);
        printf("PF13 RESET -> LED aus\r\n");
        HAL_Delay(2000);
    }
}
*/

/* void my_main(void)
{
    delayInit();
    micStart();

    uint32_t blocks = 0;
    while (1)
    {
        if (micNewLevel())
        {
            blocks++;
            if (blocks % 32 == 0)    // 32 x 15.6 ms = ~0.5 s
            {
                printf("Level: %ld\r\n", (long)micLevel());
            }
        }
    }
}
*/

/* void my_main(void)
{
    delayInit();
    micStart();
    printf("Bereit, warte 3 s...\r\n");

    while (1)
    {
        if (micRecordingStarted())
        {
            printf("Aufnahme beginnt\r\n");
        }
        if (micRecordingDone())
        {
            printf("Aufnahme fertig: %lu Samples in %lu ms\r\n",
                   (unsigned long)REC_LENGTH,
                   (unsigned long)micRecordingDurationMs());
            HAL_Delay(500);      // let the room get quiet again
            micRearm();
        }
    }
}
*/

void my_main(void)
{
    delayInit();
    micStart();
    printf("Bereit, warte 3 s...\r\n");

    while (1)
    {
        for (uint8_t n = 0; n <= LED_COUNT; n++)
        {
            ledBarShow(n);
            printf("%u LEDs\r\n", n);
            HAL_Delay(300);
        }
    }
}
