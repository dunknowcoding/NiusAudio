#ifndef NIUS_AUDIO_ES8311_CODEC_H
#define NIUS_AUDIO_ES8311_CODEC_H

#include <Arduino.h>
#include <Wire.h>

#include "../../core/NiusAudioTypes.h"

class NiusAudioEs8311Codec {
public:
    struct ClockProfile {
        uint32_t sampleRate;
        uint32_t mclkHz;
        uint8_t preDiv;
        uint8_t preMulti;
        uint8_t adcDiv;
        uint8_t dacDiv;
        uint8_t fsMode;
        uint8_t lrckHigh;
        uint8_t lrckLow;
        uint8_t bclkDiv;
        uint8_t adcOsr;
        uint8_t dacOsr;
    };

    NiusAudioEs8311Codec();

    void setAddress(uint8_t address);
    uint8_t address() const;
    void useBitClockAsMasterClock(bool enabled);

    bool beginControl(TwoWire &wire, const NiusAudioFormat &format);
    bool isConnected(TwoWire &wire);
    bool setOutputVolume(TwoWire &wire, uint8_t percent);
    bool setMute(TwoWire &wire, bool enabled);
    bool setMicrophoneGainLevel(TwoWire &wire, uint8_t level);

    const char *lastMessage() const;

private:
    bool writeRegister(TwoWire &wire, uint8_t reg, uint8_t value);
    bool readRegister(TwoWire &wire, uint8_t reg, uint8_t &value);
    bool configureClock(TwoWire &wire, const NiusAudioFormat &format);
    bool configureSerialFormat(TwoWire &wire, const NiusAudioFormat &format);
    uint8_t serialResolutionBits(uint8_t bitsPerSample) const;
    const ClockProfile *findClockProfile(const NiusAudioFormat &format) const;

    uint8_t _address;
    bool _bitClockAsMasterClock;
    const char *_lastMessage;
};

#endif
