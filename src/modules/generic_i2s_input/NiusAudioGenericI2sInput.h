#ifndef NIUS_AUDIO_GENERIC_I2S_INPUT_H
#define NIUS_AUDIO_GENERIC_I2S_INPUT_H

#include "../../core/NiusAudioBackend.h"

// Allocation-free capture driver for I2S ADC and digital-microphone modules
// that need clocks plus one data-output pin and no register control.
class NiusAudioGenericI2sInput {
public:
    NiusAudioGenericI2sInput();

    void setPins(int8_t bclkPin, int8_t wsPin, int8_t doutPin,
                 int8_t mclkPin = -1, int8_t enablePin = -1);
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample = 16,
                   uint8_t channelCount = 1);
    bool begin();
    void endAudio();
    size_t readSamples(int16_t *samples, size_t sampleCount);
    uint16_t captureAverageLevel(size_t sampleCount = 128);
    uint16_t capturePeakLevel(size_t sampleCount = 128);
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
