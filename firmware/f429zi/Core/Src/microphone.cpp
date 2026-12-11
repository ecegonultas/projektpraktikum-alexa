#include "microphone.h"
#include "main.h"
#include <cstdint>

extern I2S_HandleTypeDef hi2s2;

namespace {

constexpr uint16_t I2S_BUF_SIZE = 1000;      // 32-bit words per DMA run
constexpr uint32_t WARMUP_MS    = 3000;      // first values are meaningless (PDF p.12)

uint16_t dmaBuffer[I2S_BUF_SIZE * 2];

volatile int32_t lastLevel = 0;
volatile bool    newLevel  = false;

enum class State { Idle, Recording, Done };
volatile State state = State::Idle;

int32_t           threshold    = 4000;
int16_t           recording[REC_LENGTH];
volatile uint32_t recIndex     = 0;
volatile uint32_t recStartTick = 0;
volatile uint32_t recEndTick   = 0;
volatile bool     startedFlag  = false;
volatile bool     doneFlag     = false;

int32_t toSample(uint16_t high, uint16_t low)
{
    int32_t word = static_cast<int32_t>((static_cast<uint32_t>(high) << 16) | low);
    return word >> 14;                        // 18 valid bits, sign kept
}

bool takeFlag(volatile bool& flag)
{
    if (flag)
    {
        flag = false;
        return true;
    }
    return false;
}

void processHalf(const uint16_t* data, uint32_t halfWords)
{
    int32_t minV = INT32_MAX;
    int32_t maxV = INT32_MIN;

    for (uint32_t i = 0; i + 3 < halfWords; i += 4)   // left channel only
    {
        int32_t s = toSample(data[i], data[i + 1]);
        if (s < minV) minV = s;
        if (s > maxV) maxV = s;

        if (state == State::Recording)
        {
            recording[recIndex++] = static_cast<int16_t>(s >> 2);   // 18 -> 16 bit
            if (recIndex == REC_LENGTH)
            {
                recEndTick = HAL_GetTick();
                state      = State::Done;
                doneFlag   = true;
            }
        }
    }

    lastLevel = maxV - minV;
    newLevel  = true;

    if (state == State::Idle && HAL_GetTick() > WARMUP_MS && lastLevel > threshold)
    {
        recIndex     = 0;
        recStartTick = HAL_GetTick();
        state        = State::Recording;
        startedFlag  = true;
    }
}

} // namespace

void micStart()                     { HAL_I2S_Receive_DMA(&hi2s2, dmaBuffer, I2S_BUF_SIZE); }
bool micNewLevel()                  { return takeFlag(newLevel); }
int32_t micLevel()                  { return lastLevel; }
void micSetThreshold(int32_t t)     { threshold = t; }
bool micRecordingStarted()          { return takeFlag(startedFlag); }
bool micRecordingDone()             { return takeFlag(doneFlag); }
uint32_t micRecordingDurationMs()   { return recEndTick - recStartTick; }
const int16_t* micRecording()       { return recording; }
void micRearm()                     { state = State::Idle; }

extern "C" void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef* hi2s)
{
    if (hi2s == &hi2s2) processHalf(&dmaBuffer[0], I2S_BUF_SIZE);
}

extern "C" void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef* hi2s)
{
    if (hi2s == &hi2s2) processHalf(&dmaBuffer[I2S_BUF_SIZE], I2S_BUF_SIZE);
}
