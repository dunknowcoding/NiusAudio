#ifndef NIUS_AUDIO_WM8960_H
#define NIUS_AUDIO_WM8960_H

#include <Wire.h>

#include "../../core/NiusAudioBackend.h"

class NiusAudioWm8960Board {
public:
    // Support scope: intended first for ESP32-class boards with I2C plus
    // bidirectional digital audio. Other declared board families are
    // currently compile-safe only in NiusAudio.

    // Select which microphone input path the default control setup should use.
    enum InputPath {
        InputMic1 = 1,
        InputMic2 = 2,
        InputMic3 = 3,
    };

    NiusAudioWm8960Board();

    // Load the default control and transport pins.
    void useDefaultPins();

    // Set I2C pins and the codec address.
    void setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address = 0x1A);

    // Set the audio transport pins.
    void setAudioPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin, int8_t dinPin);

    // Choose the shared sample format.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);

    // Use a prepared Wire instance.
    void useWire(TwoWire &wire);

    // Choose which analog microphone input path should be enabled.
    void useInputPath(InputPath inputPath);

    // Enable or disable the headphone path in the default setup.
    void setHeadphoneEnabled(bool enabled);

    // Enable or disable the speaker path in the default setup.
    void setSpeakerEnabled(bool enabled);

    // Set the headphone or speaker output volume with codec register values.
    bool setOutputVolume(uint8_t volume);

    // Set the input PGA volume with codec register values.
    bool setInputVolume(uint8_t volume);

    // Mute or unmute the DAC path.
    bool setMuted(bool enabled);

    // Enable or disable the codec's internal ADC-to-DAC loopback.
    bool setLoopbackEnabled(bool enabled);

    // Initialize the codec control side and apply the default register setup.
    bool begin();

    // Start the shared transport backend after codec control is ready.
    bool beginAudio();

    // Stop audio transport.
    void endAudio();

    // Returns true when the codec responded and the register setup succeeded.
    bool codecControlReady() const;

    // Returns true when the shared audio transport is active.
    bool audioReady() const;

    // Send PCM samples to the playback path.
    size_t writeSamples(const int16_t *samples, size_t sampleCount);

    // Read PCM samples from the capture path.
    size_t readSamples(int16_t *samples, size_t sampleCount);
    const NiusAudioPins &pins() const;
    const NiusAudioFormat &format() const;
    const char *lastMessage() const;

private:
    bool probeCodec();
    bool writeRegister(uint8_t reg, uint16_t value);
    bool updateRegister(uint8_t reg, uint16_t value, uint16_t mask);
    bool applyDefaultControl();
    bool configureClocking();
    uint16_t wordLengthBits() const;
    uint16_t sampleRateClockBits() const;
    void beginWire();

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    TwoWire *_wire;
    uint8_t _address;
    InputPath _inputPath;
    bool _headphoneEnabled;
    bool _speakerEnabled;
    bool _codecControlReady;
    bool _audioReady;
    uint16_t _registerMap[56];
    const char *_lastMessage;
};

#endif
