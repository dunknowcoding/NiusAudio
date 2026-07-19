#ifndef NIUS_AUDIO_MATH_H
#define NIUS_AUDIO_MATH_H

#include <stdint.h>

// Magnitude of every signed 16-bit PCM value, including INT16_MIN, without
// relying on the target width of `int`.
inline uint16_t niusAudioPcmMagnitude(int16_t sample) {
    const int32_t wide = static_cast<int32_t>(sample);
    return static_cast<uint16_t>(wide < 0 ? -wide : wide);
}

#endif
