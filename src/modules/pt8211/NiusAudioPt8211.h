#ifndef NIUS_AUDIO_PT8211_H
#define NIUS_AUDIO_PT8211_H

#include "../../core/NiusAudioBackend.h"

class NiusAudioPt8211Board {
public:
    NiusAudioPt8211Board();

    // Support scope: intended first for boards with stable I2S-style playback.

    // Load the default PT8211 wiring profile.
    void useDefaultPins();

    // Set the serial audio output pins.
    void setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin);

    // Choose the output format used by the backend.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample = 16, uint8_t channelCount = 2);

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

    // True when the backend is ready to transmit audio.
    bool audioReady() const;

    // Current pin assignment.
    const NiusAudioPins &pins() const;

    // Current sample format.
    const NiusAudioFormat &format() const;

    // Last short status string.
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
