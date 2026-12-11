#ifndef MICROPHONE_H
#define MICROPHONE_H

#include <cstdint>

constexpr uint32_t REC_LENGTH = 16000;   // 1 s at 16 kHz

void     micStart();
bool     micNewLevel();
int32_t  micLevel();

void     micSetThreshold(int32_t threshold);
bool     micRecordingStarted();      // true once when a recording begins
bool     micRecordingDone();         // true once when all samples are stored
uint32_t micRecordingDurationMs();
const int16_t* micRecording();
void     micRearm();                 // allow the next trigger

#endif /* MICROPHONE_H */
