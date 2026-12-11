#include "led_bar.h"
#include "main.h"

namespace {

struct LedPin
{
    GPIO_TypeDef* port;
    uint16_t      pin;
};

const LedPin LEDS[LED_COUNT] = {
    {LED0_GPIO_Port, LED0_Pin}, {LED1_GPIO_Port, LED1_Pin},
    {LED2_GPIO_Port, LED2_Pin}, {LED3_GPIO_Port, LED3_Pin},
    {LED4_GPIO_Port, LED4_Pin}, {LED5_GPIO_Port, LED5_Pin},
    {LED6_GPIO_Port, LED6_Pin}, {LED7_GPIO_Port, LED7_Pin},
    {LED8_GPIO_Port, LED8_Pin}, {LED9_GPIO_Port, LED9_Pin},
};

} // namespace

void ledBarShow(uint8_t count)
{
    if (count > LED_COUNT)
    {
        count = LED_COUNT;
    }
    for (uint8_t i = 0; i < LED_COUNT; i++)
    {
        HAL_GPIO_WritePin(LEDS[i].port, LEDS[i].pin,
                          (i < count) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}
