#ifndef NIUS_AUDIO_PCM5122_H
#define NIUS_AUDIO_PCM5122_H

#include <Wire.h>

#include "../../core/NiusAudioBackend.h"

class NiusAudioPcm5122Board {
public:
    enum SerialFormat {
        FormatI2S,
        FormatLeftJustified,
        FormatRightJustified,
        FormatTdm,
    };

    NiusAudioPcm5122Board();

    // Support scope: intended first for ESP32-class boards with I2C plus I2S
    // playback. Other declared board families are currently compile-safe only.

    // Load a practical default wiring profile for boards that expose both I2S
    // audio pins and I2C control pins.
    void useDefaultPins();

    // Set the I2C pins, control address, and optional hardware mode pins.
    void setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address = 0x4C, int8_t mode1Pin = -1, int8_t mode2Pin = -1);

    // Set the I2S output pins and optional external master clock pin.
    void setAudioPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t mclkPin = -1);

    // Choose the output format used by the backend.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);

    // Use a prepared Wire instance.
    void useWire(TwoWire &wire);

    // Select hardware mode when the board is strapped without I2C control.
    void useHardwareMode();

    // Select I2C control mode when the board exposes SDA and SCL.
    void useI2cMode();

    // Select the serial audio format for the control register path.
    void useI2sFormat();
    void useLeftJustifiedFormat();
    void useRightJustifiedFormat();
    void useTdmFormat();

    // Store a reusable default tone.
    void setDefaultTone(uint16_t frequencyHz, uint16_t amplitude = 12000);

    // Set stereo output volume in dB.
    bool setVolumeDb(float leftDb, float rightDb);

    // Enable or disable digital mute.
    bool setMuted(bool enabled);

    // Enable or disable the on-chip de-emphasis filter.
    bool setDeEmphasisEnabled(bool enabled);

    // Enable or disable auto mute.
    bool setAutoMuteEnabled(bool enabled);

    // Enable or disable PLL use in the control path.
    bool setPllEnabled(bool enabled);

    // Initialize control-side features.
    bool begin();

    // Start the audio transport backend.
    bool beginAudio();

    // Stop the audio transport backend.
    void endAudio();

    // Play a square-wave tone immediately.
    bool playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude = 12000);

    // Play the stored default tone.
    bool playDefaultTone(uint16_t durationMs);

    // Send raw signed PCM samples to the DAC path.
    size_t writeSamples(const int16_t *samples, size_t sampleCount);

    // Returns true when I2C or hardware mode setup completed.
    bool controlReady() const;

    // Returns true when the audio transport is active.
    bool audioReady() const;

    // Current pin assignment.
    const NiusAudioPins &pins() const;

    // Current sample format.
    const NiusAudioFormat &format() const;

    // Last short status string.
    const char *lastMessage() const;

private:
    bool probeCodec();
    void beginWire();
    void applyModePins();
    bool selectPage(uint8_t page);
    bool writeRegister(uint8_t reg, uint8_t value);
    bool updateRegisterBits(uint8_t reg, uint8_t value, uint8_t mask);
    bool applyDefaultControl();
    uint8_t serialFormatBits() const;
    uint8_t wordLengthBits() const;
    uint8_t volumeRegisterValue(float db) const;

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    TwoWire *_wire;
    uint8_t _address;
    int8_t _mode1Pin;
    int8_t _mode2Pin;
    bool _hardwareMode;
    SerialFormat _serialFormat;
    bool _deEmphasisEnabled;
    bool _autoMuteEnabled;
    bool _pllEnabled;
    bool _muted;
    bool _controlReady;
    bool _audioReady;
    uint8_t _page;
    uint16_t _defaultToneFrequency;
    uint16_t _defaultToneAmplitude;
    float _leftVolumeDb;
    float _rightVolumeDb;
    const char *_lastMessage;
};

#endif
