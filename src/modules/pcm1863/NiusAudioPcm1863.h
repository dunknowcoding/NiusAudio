#ifndef NIUS_AUDIO_PCM1863_H
#define NIUS_AUDIO_PCM1863_H

#include <Wire.h>

#include "../../core/NiusAudioBackend.h"

class NiusAudioPcm1863Board {
public:
    NiusAudioPcm1863Board();

    // Support scope: intended first for ESP32-class boards with I2C plus I2S capture.

    void useDefaultPins();
    void setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address = 0x4A, int8_t pdnPin = -1);
    void setAudioPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin);
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 2);
    void useWire(TwoWire &wire);
    void setInputGainDb(float inputGainDb);
    float inputGainDb() const;
    void setPoweredDown(bool enabled);
    bool begin();
    bool beginAudio();
    void endAudio();
    bool codecControlReady() const;
    bool audioReady() const;
    size_t readSamples(int16_t *samples, size_t sampleCount);
    uint16_t captureAverageLevel(size_t sampleCount = 128);
    uint16_t capturePeakLevel(size_t sampleCount = 128);
    const NiusAudioPins &pins() const;
    const NiusAudioFormat &format() const;
    const char *lastMessage() const;

private:
    void beginWire();
    bool probeCodec();
    void applyPowerState();

    NiusAudioPins _pins;
    NiusAudioFormat _format;
    TwoWire *_wire;
    uint8_t _address;
    float _inputGainDb;
    bool _poweredDown;
    bool _codecControlReady;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
