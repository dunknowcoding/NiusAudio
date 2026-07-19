#ifndef NIUS_AUDIO_WEACT_ES8311_H
#define NIUS_AUDIO_WEACT_ES8311_H

#include <Wire.h>

#include "../../core/NiusAudioTypes.h"
#include "../../codecs/es8311/NiusAudioEs8311Codec.h"

class NiusAudioWeActEs8311Board {
public:
    NiusAudioWeActEs8311Board();

    // Support scope: transport-complete on ESP32 today. Other declared board
    // families are compile-safe in the library, but not yet transport-complete
    // for this codec module.

    // Load the default wiring profile for the WeAct ES8311 + NS4150B module.
    void useDefaultPins();

    // Override the control-side pins: shutdown, I2C, and master clock.
    void setControlPins(int8_t sdPin, int8_t sdaPin, int8_t sclPin, int8_t mclkPin);

    // Override the audio-side pins: bit clock, codec data out, word select, and data in.
    void setAudioPins(int8_t bclkPin, int8_t doutPin, int8_t wsPin, int8_t dinPin);

    // Select the sample rate, sample width, and channel count used by transport.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount);

    // Change the ES8311 I2C address if a board variant uses a different strap.
    void setCodecAddress(uint8_t address);

    // Use an already prepared Wire instance instead of the global one.
    void useWire(TwoWire &wire);

    // Bring up the codec control side only.
    bool begin();

    // Start the audio transport after codec control is ready.
    bool beginAudio();

    // Stop the transport backend.
    void endAudio();

    // True when the backend can play audio on the current platform.
    bool canPlay() const;

    // True when the backend can capture audio on the current platform.
    bool canRecord() const;

    // True when the ES8311 is responding and configured over I2C.
    bool codecControlReady() const;

    // True when audio transport is active.
    bool audioReady() const;

    // Send raw signed PCM samples to the board.
    size_t writeSamples(const int16_t *samples, size_t sampleCount);

    // Read raw signed PCM samples from the board.
    size_t readSamples(int16_t *samples, size_t sampleCount);

    // Set the speaker output volume using a 0-100 percentage.
    bool setOutputVolume(uint8_t percent);

    // Mute or unmute the output path.
    bool setMuted(bool enabled);

    // Set the ES8311 microphone gain level using the codec's gain steps.
    bool setMicrophoneGainLevel(uint8_t level);

    // Capture a short window and return the average microphone level.
    uint16_t captureAverageLevel(size_t sampleCount = 128);

    // Capture a short window and return the peak microphone level.
    uint16_t capturePeakLevel(size_t sampleCount = 128);

    // Generate a simple square-wave tone for speaker verification.
    bool playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude = 12000);

    // Play a tone and then sample the microphone so a sketch can verify both paths.
    bool playAndCaptureTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude, uint16_t *averageLevel, uint16_t *peakLevel);

    // Current pin assignment.
    const NiusAudioPins &pins() const;

    // Current sample format.
    const NiusAudioFormat &format() const;

    // Last short status string from the module.
    const char *lastMessage() const;

private:
    void beginWire();
    void enableBoardPower();

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    NiusAudioEs8311Codec _codec;
    TwoWire *_wire;
    bool _codecControlReady;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
