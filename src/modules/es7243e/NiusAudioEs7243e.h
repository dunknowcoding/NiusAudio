#ifndef NIUS_AUDIO_ES7243E_H
#define NIUS_AUDIO_ES7243E_H

#include <Wire.h>

#include "../../core/NiusAudioBackend.h"

class NiusAudioEs7243eBoard {
public:
    NiusAudioEs7243eBoard();

    // Support scope: intended first for ESP32-class boards with I2C plus I2S
    // capture. Other declared board families are currently compile-safe only.

    // Load the default I2C and I2S pin profile.
    void useDefaultPins();

    // Set the I2C pins and the ADC address.
    void setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address = 0x13);

    // Set the transport clock and data pins.
    void setAudioPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin);

    // Choose the capture format.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);

    // Use a prepared Wire instance.
    void useWire(TwoWire &wire);

    // Set the microphone gain in dB using the chip's supported steps.
    bool setMicGainDb(float micGainDb);

    // Read back the currently selected microphone gain.
    float micGainDb() const;

    // Initialize the ES7243E control side and apply the default register sequence.
    bool begin();

    // Start the shared audio transport after control is ready.
    bool beginAudio();

    // Stop audio transport.
    void endAudio();

    // Returns true when the ADC responded and default setup succeeded.
    bool codecControlReady() const;

    // Returns true when the audio transport is active.
    bool audioReady() const;

    // Read PCM samples from the ADC path.
    size_t readSamples(int16_t *samples, size_t sampleCount);
    const NiusAudioPins &pins() const;
    const NiusAudioFormat &format() const;
    const char *lastMessage() const;

private:
    void beginWire();
    bool probeCodec();
    bool writeRegister(uint8_t reg, uint8_t value);
    bool configureDefaultControl();
    bool configureMicGain();
    uint8_t gainRegisterValue(float micGainDb) const;

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    TwoWire *_wire;
    uint8_t _address;
    float _micGainDb;
    bool _codecControlReady;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
