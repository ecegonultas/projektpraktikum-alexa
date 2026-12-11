#ifndef LED_BAR_H
#define LED_BAR_H

#include <cstdint>

constexpr uint8_t LED_COUNT = 10;

void ledBarShow(uint8_t count);    // lights LED0 .. LED(count-1)

#endif /* LED_BAR_H */
