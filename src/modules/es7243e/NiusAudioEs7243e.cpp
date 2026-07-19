#include "NiusAudioEs7243e.h"

namespace {
const uint8_t kEs7243Reset00 = 0x00;
const uint8_t kEs7243Clock01 = 0x01;
const uint8_t kEs7243Clock02 = 0x02;
const uint8_t kEs7243Clock03 = 0x03;
const uint8_t kEs7243Clock04 = 0x04;
const uint8_t kEs7243Clock05 = 0x05;
const uint8_t kEs7243Clock06 = 0x06;
const uint8_t kEs7243Clock07 = 0x07;
const uint8_t kEs7243Clock08 = 0x08;
const uint8_t kEs7243Clock09 = 0x09;
const uint8_t kEs7243Sdp0A = 0x0A;
const uint8_t kEs7243Sdp0B = 0x0B;
const uint8_t kEs7243Adc0D = 0x0D;
const uint8_t kEs7243Adc0E = 0x0E;
const uint8_t kEs7243Adc0F = 0x0F;
const uint8_t kEs7243Adc14 = 0x14;
const uint8_t kEs7243Adc15 = 0x15;
const uint8_t kEs7243Analog16 = 0x16;
const uint8_t kEs7243Analog17 = 0x17;
const uint8_t kEs7243Analog18 = 0x18;
const uint8_t kEs7243Analog19 = 0x19;
const uint8_t kEs7243Analog1A = 0x1A;
const uint8_t kEs7243Analog1B = 0x1B;
const uint8_t kEs7243Analog1C = 0x1C;
const uint8_t kEs7243Analog1E = 0x1E;
const uint8_t kEs7243Analog1F = 0x1F;
const uint8_t kEs7243Analog20 = 0x20;
const uint8_t kEs7243Analog21 = 0x21;
const uint8_t kEs7243TestF9 = 0xF9;
}

NiusAudioEs7243eBoard::NiusAudioEs7243eBoard()
    : _wire(&Wire), _address(0x10), _micGainDb(24.0f), _codecControlReady(false), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioEs7243eBoard::useDefaultPins() {
    _pins.sdaPin = 8;
    _pins.sclPin = 9;
    _pins.mclkPin = 10;
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.doutPin = 12;
}

void NiusAudioEs7243eBoard::setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address) {
    _pins.sdaPin = sdaPin;
    _pins.sclPin = sclPin;
    _address = address;
}

void NiusAudioEs7243eBoard::setAudioPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin) {
    _pins.mclkPin = mclkPin;
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.doutPin = doutPin;
}

void NiusAudioEs7243eBoard::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioEs7243eBoard::useWire(TwoWire &wire) {
    _wire = &wire;
}

bool NiusAudioEs7243eBoard::setMicGainDb(float micGainDb) {
    if (micGainDb < 0.0f) {
        micGainDb = 0.0f;
    }
    if (micGainDb > 37.5f) {
        micGainDb = 37.5f;
    }
    _micGainDb = micGainDb;
    if (_codecControlReady) {
        return configureMicGain();
    }
    return true;
}

float NiusAudioEs7243eBoard::micGainDb() const {
    return _micGainDb;
}

bool NiusAudioEs7243eBoard::begin() {
    beginWire();
    _codecControlReady = probeCodec();
    if (!_codecControlReady) {
        return false;
    }
    if (!configureDefaultControl()) {
        _codecControlReady = false;
        return false;
    }
    _lastMessage = "ES7243E control is ready.";
    return true;
}

bool NiusAudioEs7243eBoard::beginAudio() {
    if (!_codecControlReady && !begin()) {
        return false;
    }
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "ES7243E audio transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioEs7243eBoard::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "ES7243E audio transport stopped.";
}

bool NiusAudioEs7243eBoard::codecControlReady() const {
    return _codecControlReady;
}

bool NiusAudioEs7243eBoard::audioReady() const {
    return _audioReady;
}

size_t NiusAudioEs7243eBoard::readSamples(int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::readMonoSamples(samples, sampleCount) : 0;
}

const NiusAudioPins &NiusAudioEs7243eBoard::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioEs7243eBoard::format() const {
    return _format;
}

const char *NiusAudioEs7243eBoard::lastMessage() const {
    return _lastMessage;
}

void NiusAudioEs7243eBoard::beginWire() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    _wire->begin(_pins.sdaPin, _pins.sclPin, 400000U);
#elif defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_MBED_RP2040) || defined(ARDUINO_ARCH_RP2350) || defined(ARDUINO_ARCH_MBED_RP2350)
    _wire->setSDA(_pins.sdaPin);
    _wire->setSCL(_pins.sclPin);
    _wire->setClock(400000U);
    _wire->begin();
#else
    _wire->begin();
#endif
}

bool NiusAudioEs7243eBoard::probeCodec() {
    _wire->beginTransmission(_address);
    if (_wire->endTransmission() != 0) {
        _lastMessage = "ES7243E did not respond on I2C.";
        return false;
    }
    _lastMessage = "ES7243E responded on I2C.";
    return true;
}

bool NiusAudioEs7243eBoard::writeRegister(uint8_t reg, uint8_t value) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->write(value);
    return _wire->endTransmission() == 0;
}

bool NiusAudioEs7243eBoard::configureDefaultControl() {
    const bool result =
        writeRegister(kEs7243Clock01, 0x3A) &&
        writeRegister(kEs7243Reset00, 0x80) &&
        writeRegister(kEs7243TestF9, 0x00) &&
        writeRegister(kEs7243Clock04, 0x02) &&
        writeRegister(kEs7243Clock04, 0x01) &&
        writeRegister(kEs7243TestF9, 0x01) &&
        writeRegister(kEs7243Reset00, 0x1E) &&
        writeRegister(kEs7243Clock01, 0x00) &&
        writeRegister(kEs7243Clock02, 0x00) &&
        writeRegister(kEs7243Clock03, 0x20) &&
        writeRegister(kEs7243Clock04, 0x01) &&
        writeRegister(kEs7243Adc0D, 0x00) &&
        writeRegister(kEs7243Clock05, 0x00) &&
        writeRegister(kEs7243Clock06, 0x03) &&
        writeRegister(kEs7243Clock07, 0x00) &&
        writeRegister(kEs7243Clock08, 0xFF) &&
        writeRegister(kEs7243Clock09, 0xCA) &&
        writeRegister(kEs7243Sdp0A, 0x85) &&
        writeRegister(kEs7243Sdp0B, 0x00) &&
        writeRegister(kEs7243Adc0E, 0xBF) &&
        writeRegister(kEs7243Adc0F, 0x80) &&
        writeRegister(kEs7243Adc14, 0x0C) &&
        writeRegister(kEs7243Adc15, 0x0C) &&
        writeRegister(kEs7243Analog17, 0x02) &&
        writeRegister(kEs7243Analog18, 0x26) &&
        writeRegister(kEs7243Analog19, 0x77) &&
        writeRegister(kEs7243Analog1A, 0xF4) &&
        writeRegister(kEs7243Analog1B, 0x66) &&
        writeRegister(kEs7243Analog1C, 0x44) &&
        writeRegister(kEs7243Analog1E, 0x00) &&
        writeRegister(kEs7243Analog1F, 0x0C) &&
        writeRegister(kEs7243Analog20, 0x1A) &&
        writeRegister(kEs7243Analog21, 0x1A) &&
        writeRegister(kEs7243Reset00, 0x80) &&
        writeRegister(kEs7243Clock01, 0x3A) &&
        writeRegister(kEs7243Analog16, 0x3F) &&
        writeRegister(kEs7243Analog16, 0x00) &&
        writeRegister(kEs7243TestF9, 0x00) &&
        writeRegister(kEs7243Clock04, 0x01) &&
        writeRegister(kEs7243Analog17, 0x01);
    if (!result) {
        _lastMessage = "ES7243E default control setup failed.";
        return false;
    }
    return configureMicGain();
}

bool NiusAudioEs7243eBoard::configureMicGain() {
    const uint8_t regValue = gainRegisterValue(_micGainDb);
    const bool result = writeRegister(kEs7243Analog20, static_cast<uint8_t>(0x10 | regValue)) && writeRegister(kEs7243Analog21, static_cast<uint8_t>(0x10 | regValue));
    _lastMessage = result ? "ES7243E microphone gain updated." : "ES7243E microphone gain update failed.";
    return result;
}

uint8_t NiusAudioEs7243eBoard::gainRegisterValue(float micGainDb) const {
    micGainDb += 0.5f;
    if (micGainDb <= 33.0f) {
        return static_cast<uint8_t>(micGainDb / 3.0f);
    }
    if (micGainDb < 36.0f) {
        return 12;
    }
    if (micGainDb < 37.0f) {
        return 13;
    }
    return 14;
}
