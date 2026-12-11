#include "microphone.h"
#include "main.h"
#include <cstdint>

extern I2S_HandleTypeDef hi2s2;

namespace {

constexpr uint16_t I2S_BUF_SIZE = 1000;      // 32-bit words per DMA run
uint16_t dmaBuffer[I2S_BUF_SIZE * 2];        // DMA writes 16-bit half words

volatile int32_t lastLevel = 0;
volatile bool    newLevel  = false;

// Two half words form one 32-bit frame. Only the upper 18 bits are valid,
// so shift right by 14. The arithmetic shift keeps the sign.
int32_t toSample(uint16_t high, uint16_t low)
{
    int32_t word = static_cast<int32_t>((static_cast<uint32_t>(high) << 16) | low);
    return word >> 14;
}

// One stereo frame = 4 half words: [L high, L low, R high, R low].
// SEL is tied to GND, so only the left channel carries data.
void processHalf(const uint16_t* data, uint32_t halfWords)
{
    int32_t minV = INT32_MAX;
    int32_t maxV = INT32_MIN;
    for (uint32_t i = 0; i + 3 < halfWords; i += 4)
    {
        int32_t s = toSample(data[i], data[i + 1]);
        if (s < minV) minV = s;
        if (s > maxV) maxV = s;
    }
    lastLevel = maxV - minV;    // peak-to-peak, independent of the DC offset
    newLevel  = true;
}

} // namespace

void micStart()
{
    HAL_I2S_Receive_DMA(&hi2s2, dmaBuffer, I2S_BUF_SIZE);
}

bool micNewLevel()
{
    if (newLevel)
    {
        newLevel = false;
        return true;
    }
    return false;
}

int32_t micLevel()
{
    return lastLevel;
}

extern "C" void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef* hi2s)
{
    if (hi2s == &hi2s2) processHalf(&dmaBuffer[0], I2S_BUF_SIZE);
}

extern "C" void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef* hi2s)
{
    if (hi2s == &hi2s2) processHalf(&dmaBuffer[I2S_BUF_SIZE], I2S_BUF_SIZE);
}
