#ifndef NIUS_AUDIO_BACKEND_H
#define NIUS_AUDIO_BACKEND_H

#include <stddef.h>
#include <stdint.h>

#include "NiusAudioTypes.h"

class NiusAudioBackend {
public:
    static const char *platformName();
    static const char *backendStatus();
    static bool supportsPlayback();
    static bool supportsRecording();
    static bool supportsCodecControl();
    static bool beginAudio(const NiusAudioPins &pins,
                           const NiusAudioFormat &format,
                           bool wide16BitSlots = false);
    static void endAudio();
    static bool audioActive();
    static size_t writeMonoSamples(const int16_t *samples, size_t sampleCount);
    static size_t readMonoSamples(int16_t *samples, size_t sampleCount);
};

#endif
