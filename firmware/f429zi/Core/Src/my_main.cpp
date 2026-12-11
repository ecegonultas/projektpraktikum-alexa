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

/* void my_main(void)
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
*/

namespace {

// Each step is 1.6x the previous one (logarithmic, like dB)
const int32_t LED_STEPS[LED_COUNT] = {
    250, 400, 640, 1024, 1638, 2621, 4194, 6711, 10737, 17180
};

uint8_t levelToLeds(int32_t level)
{
    uint8_t n = 0;
    while (n < LED_COUNT && level >= LED_STEPS[n])
    {
        n++;
    }
    return n;
}

} // namespace

void my_main(void)
{
    delayInit();
    micStart();
    printf("Bereit, warte 3 s...\r\n");

    bool socketIsOn = false;

    while (1)
    {
        // 1.6: show the volume continuously
        if (micNewLevel())
        {
            ledBarShow(levelToLeds(micLevel()));
        }

        // 1.6 + 1.7: threshold exceeded -> toggle socket, recording runs in background
        if (micRecordingStarted())
        {
            printf("Aufnahme beginnt\r\n");
            socketIsOn = !socketIsOn;
            if (socketIsOn)
            {
                socketOn();
            }
            else
            {
                socketOff();
            }
            printf("Steckdose %s\r\n", socketIsOn ? "AN" : "AUS");
        }

        if (micRecordingDone())
        {
            printf("Aufnahme fertig: %lu Samples in %lu ms\r\n",
                   (unsigned long)REC_LENGTH,
                   (unsigned long)micRecordingDurationMs());
            HAL_Delay(500);
            micRearm();
        }
    }
}

