#ifndef MICROPHONE_H
#define MICROPHONE_H

#include <cstdint>

void    micStart();
bool    micNewLevel();
int32_t micLevel();

#endif /* MICROPHONE_H */
