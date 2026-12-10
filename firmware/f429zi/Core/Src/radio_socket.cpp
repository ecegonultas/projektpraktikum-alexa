#include "radio_socket.h"
#include "main.h"
#include "delay.h"
#include <cstdint>

namespace {

constexpr uint16_t CODE_ON   = 0b111111000010;
constexpr uint16_t CODE_OFF  = 0b111111000001;
constexpr int      CODE_BITS = 12;
constexpr int      REPEATS   = 10;

// The transistor inverts the signal:
// pin RESET -> transistor off -> DATA high (transmitter sends)
// pin SET   -> transistor on  -> DATA low  (transmitter silent)
void transmit(uint32_t highPulses, uint32_t lowPulses)
{
    HAL_GPIO_WritePin(RF_SEND_GPIO_Port, RF_SEND_Pin, GPIO_PIN_RESET);
    delay350Microseconds(highPulses);
    HAL_GPIO_WritePin(RF_SEND_GPIO_Port, RF_SEND_Pin, GPIO_PIN_SET);
    delay350Microseconds(lowPulses);
}

void sendSequence(uint16_t code)
{
    for (int r = 0; r < REPEATS; r++)
    {
        for (int i = CODE_BITS - 1; i >= 0; i--)
        {
            transmit(1, 3);
            if ((code >> i) & 1)
            {
                transmit(1, 3);   // bit 1
            }
            else
            {
                transmit(3, 1);   // bit 0
            }
        }
        transmit(1, 31);          // end of sequence
    }
}

} // namespace

void socketOn()
{
    sendSequence(CODE_ON);
}

void socketOff()
{
    sendSequence(CODE_OFF);
}
