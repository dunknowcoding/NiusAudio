#ifndef NIUS_AUDIO_MATH_H
#define NIUS_AUDIO_MATH_H

#include <stddef.h>
#include <stdint.h>

// Magnitude of every signed 16-bit PCM value, including INT16_MIN, without
// relying on the target width of `int`.
inline uint16_t niusAudioPcmMagnitude(int16_t sample) {
    const int32_t wide = static_cast<int32_t>(sample);
    return static_cast<uint16_t>(wide < 0 ? -wide : wide);
}

// Compute both levels from one complete 256-sample diagnostic window.
// Leave output parameters unchanged when any chunk is short.
template <class Read>
bool niusAudioCaptureToneLevels(Read read, uint16_t *average, uint16_t *peak) {
    int16_t buffer[64];
    uint32_t total = 0;
    uint16_t maximum = 0;
    for (size_t block = 0; block < 4; ++block) {
        const size_t count = sizeof(buffer) / sizeof(buffer[0]);
        if (read(buffer, count) != count) {
            return false;
        }
        for (size_t i = 0; i < count; ++i) {
            const uint16_t magnitude = niusAudioPcmMagnitude(buffer[i]);
            total += magnitude;
            if (magnitude > maximum) {
                maximum = magnitude;
            }
        }
    }
    if (average != nullptr) {
        *average = static_cast<uint16_t>(total / 256);
    }
    if (peak != nullptr) {
        *peak = maximum;
    }
    return true;
}

#endif
