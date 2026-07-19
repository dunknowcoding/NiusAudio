#ifndef NIUS_AUDIO_MAX98357_H
#define NIUS_AUDIO_MAX98357_H

#include "../../core/NiusAudioBackend.h"

class NiusAudioMax98357Board {
public:
    NiusAudioMax98357Board();

    // Support scope: transport-complete on ESP32 with I2S output. Other
    // board families are currently compile-safe only for this module.

    // Load the default I2S output wiring profile.
    void useDefaultPins();

    // Set I2S output pins and the optional shutdown pin.
    void setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t sdPin = -1);

    // Choose the audio format used by the transport backend.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 1);

    // Store a reusable default tone.
    void setDefaultTone(uint16_t frequencyHz, uint16_t amplitude = 12000);

    // Drive the optional shutdown pin high or low.
    void setEnabled(bool enabled);

    // Start the transport backend.
    bool begin();

    // Stop the transport backend.
    void endAudio();

    // Play a square-wave test tone immediately.
    bool playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude = 12000);

    // Play the stored default tone.
    bool playDefaultTone(uint16_t durationMs);

    // Send raw signed PCM samples to the amplifier path.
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
    void enableBoardPower();

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    uint16_t _defaultToneFrequency;
    uint16_t _defaultToneAmplitude;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
