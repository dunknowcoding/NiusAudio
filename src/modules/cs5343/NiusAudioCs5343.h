#ifndef NIUS_AUDIO_CS5343_H
#define NIUS_AUDIO_CS5343_H

#include "../../core/NiusAudioBackend.h"

class NiusAudioCs5343Board {
public:
    NiusAudioCs5343Board();

    // Support scope: intended first for boards with stable I2S-style capture.

    void useDefaultPins();
    void setPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin, int8_t powerPin = -1);
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);
    void setPowered(bool enabled);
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
    void applyPowerState();

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    bool _powered;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
