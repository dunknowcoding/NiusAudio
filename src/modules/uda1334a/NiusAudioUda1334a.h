#ifndef NIUS_AUDIO_UDA1334A_H
#define NIUS_AUDIO_UDA1334A_H

#include "../../core/NiusAudioBackend.h"

class NiusAudioUda1334aBoard {
public:
    NiusAudioUda1334aBoard();

    // Load the default I2S DAC wiring profile.
    void useDefaultPins();

    // Set I2S output pins and the optional board mode pins.
    void setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t formatPin0 = -1, int8_t formatPin1 = -1, int8_t deEmphasisPin = -1);

    // Choose the output format used by the backend.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);

    // Use I2S mode on boards that expose hardware format selection pins.
    void useI2sFormat();

    // Use left-justified mode on boards that expose hardware format selection pins.
    void useLeftJustifiedFormat();

    // Enable or disable hardware de-emphasis when the board exposes that pin.
    void setDeEmphasisEnabled(bool enabled);

    // Store a reusable default tone.
    void setDefaultTone(uint16_t frequencyHz, uint16_t amplitude = 12000);

    // Start the DAC transport backend.
    bool begin();

    // Stop the DAC transport backend.
    void endAudio();

    // Play a square-wave tone immediately.
    bool playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude = 12000);

    // Play the stored default tone.
    bool playDefaultTone(uint16_t durationMs);

    // Send raw signed PCM samples to the DAC path.
    size_t writeSamples(const int16_t *samples, size_t sampleCount);

    bool audioReady() const;
    const NiusAudioPins &pins() const;
    const NiusAudioFormat &format() const;
    const char *lastMessage() const;

private:
    void applyBoardMode();

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    int8_t _formatPin0;
    int8_t _formatPin1;
    int8_t _deEmphasisPin;
    bool _useI2sFormat;
    bool _deEmphasisEnabled;
    uint16_t _defaultToneFrequency;
    uint16_t _defaultToneAmplitude;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
