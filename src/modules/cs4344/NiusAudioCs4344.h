#ifndef NIUS_AUDIO_CS4344_H
#define NIUS_AUDIO_CS4344_H

#include "../../core/NiusAudioBackend.h"

class NiusAudioCs4344Board {
public:
    NiusAudioCs4344Board();

    // Support scope: intended first for boards with stable I2S-style playback.

    void useDefaultPins();
    void setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t mclkPin = -1);
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);
    void setDefaultTone(uint16_t frequencyHz, uint16_t amplitude = 12000);
    bool begin();
    void endAudio();
    bool playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude = 12000);
    bool playDefaultTone(uint16_t durationMs);
    size_t writeSamples(const int16_t *samples, size_t sampleCount);
    bool audioReady() const;
    const NiusAudioPins &pins() const;
    const NiusAudioFormat &format() const;
    const char *lastMessage() const;

private:
    NiusAudioPins _pins;
    NiusAudioFormat _format;
    uint16_t _defaultToneFrequency;
    uint16_t _defaultToneAmplitude;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
