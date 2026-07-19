#ifndef NIUS_AUDIO_GENERIC_I2S_OUTPUT_H
#define NIUS_AUDIO_GENERIC_I2S_OUTPUT_H

#include "../../core/NiusAudioBackend.h"

// Allocation-free playback driver for I2S modules that need no software
// control plane. It covers common DIN/BCLK/WS breakouts and lets the sketch
// retain explicit ownership of optional enable and MCLK wiring.
class NiusAudioGenericI2sOutput {
public:
    NiusAudioGenericI2sOutput();

    void setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin,
                 int8_t mclkPin = -1, int8_t enablePin = -1);
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample = 16,
                   uint8_t channelCount = 2);
    bool begin();
    void endAudio();
    bool writeSamples(const int16_t *samples, size_t sampleCount);
    bool playTone(uint16_t frequencyHz, uint16_t durationMs,
                  uint16_t amplitude = 12000);
    bool audioReady() const;
    const NiusAudioPins &pins() const;
    const NiusAudioFormat &format() const;
    const char *lastMessage() const;

private:
    NiusAudioPins _pins;
    NiusAudioFormat _format;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
