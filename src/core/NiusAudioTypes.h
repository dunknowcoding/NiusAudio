#ifndef NIUS_AUDIO_TYPES_H
#define NIUS_AUDIO_TYPES_H

#include <Arduino.h>

// Common pin bundle shared by transport-only boards and codec-style boards.
struct NiusAudioPins {
    int8_t sdPin;
    int8_t sdaPin;
    int8_t sclPin;
    int8_t mclkPin;
    int8_t bclkPin;
    int8_t doutPin;
    int8_t wsPin;
    int8_t dinPin;
    int8_t powerPin;
    int8_t mutePin;

    NiusAudioPins()
        : sdPin(-1),
          sdaPin(-1),
          sclPin(-1),
          mclkPin(-1),
          bclkPin(-1),
          doutPin(-1),
          wsPin(-1),
          dinPin(-1),
          powerPin(-1),
          mutePin(-1) {}
};

// Shared audio format description used by all module classes.
struct NiusAudioFormat {
    uint32_t sampleRate;
    uint8_t bitsPerSample;
    uint8_t channelCount;

    NiusAudioFormat()
        : sampleRate(16000UL), bitsPerSample(16), channelCount(1) {}
};

#endif
