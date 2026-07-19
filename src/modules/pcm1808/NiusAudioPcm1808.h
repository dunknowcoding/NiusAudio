#ifndef NIUS_AUDIO_PCM1808_H
#define NIUS_AUDIO_PCM1808_H

#include "../../core/NiusAudioBackend.h"

class NiusAudioPcm1808Board {
public:
    NiusAudioPcm1808Board();

    // Support scope: best current fit is ESP32 with I2S capture and suitable
    // clocking. Other board families are compile-safe only for this module.

    // Load the default I2S ADC wiring profile.
    void useDefaultPins();

    // Set the clock, data, power, and format-select pins used by the module.
    void setPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin, int8_t pdwnPin = -1, int8_t fmt0Pin = -1, int8_t fmt1Pin = -1);

    // Choose the capture format used by the backend.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);

    // Select the common I2S serial format.
    void useI2sFormat();

    // Select the left-justified serial format when a board is strapped that way.
    void useLeftJustifiedFormat();

    // Control the optional power-down pin.
    void setPoweredDown(bool enabled);

    // Start the input transport backend.
    bool begin();

    // Stop the input transport backend.
    void endAudio();

    // Read raw signed PCM samples from the ADC path.
    size_t readSamples(int16_t *samples, size_t sampleCount);

    // Capture a short window and return the average absolute signal level.
    uint16_t captureAverageLevel(size_t sampleCount = 128);

    // Capture a short window and return the peak absolute signal level.
    uint16_t capturePeakLevel(size_t sampleCount = 128);

    // True when the backend is ready to capture audio.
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
    int8_t _formatPin0;
    int8_t _formatPin1;
    bool _leftJustified;
    bool _poweredDown;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
