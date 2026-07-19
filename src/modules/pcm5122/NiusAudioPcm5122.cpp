#include "NiusAudioPcm5122.h"

namespace {
const uint8_t kRegPageSelect = 0x00;
const uint8_t kRegReset = 0x01;
const uint8_t kRegStandby = 0x02;
const uint8_t kRegMute = 0x03;
const uint8_t kRegPll = 0x04;
const uint8_t kRegDeemphasis = 0x07;
const uint8_t kRegPllRef = 0x0D;
const uint8_t kRegDacClockSource = 0x0E;
const uint8_t kRegErrorDetect = 0x25;
const uint8_t kRegI2sConfig = 0x28;
const uint8_t kRegVolumeLeft = 0x3D;
const uint8_t kRegVolumeRight = 0x3E;
const uint8_t kRegAutoMute = 0x41;
}

NiusAudioPcm5122Board::NiusAudioPcm5122Board()
    : _wire(&Wire),
      _address(0x4C),
      _mode1Pin(-1),
      _mode2Pin(-1),
      _hardwareMode(true),
      _serialFormat(FormatI2S),
      _deEmphasisEnabled(false),
      _autoMuteEnabled(false),
      _pllEnabled(true),
      _muted(true),
      _controlReady(false),
      _audioReady(false),
      _page(0xFF),
      _defaultToneFrequency(440),
      _defaultToneAmplitude(12000),
      _leftVolumeDb(0.0f),
      _rightVolumeDb(0.0f),
      _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioPcm5122Board::useDefaultPins() {
    _pins.sdaPin = 8;
    _pins.sclPin = 9;
    _pins.mclkPin = -1;
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.dinPin = 11;
    _pins.doutPin = -1;
}

void NiusAudioPcm5122Board::setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address, int8_t mode1Pin, int8_t mode2Pin) {
    _pins.sdaPin = sdaPin;
    _pins.sclPin = sclPin;
    _address = address;
    _mode1Pin = mode1Pin;
    _mode2Pin = mode2Pin;
}

void NiusAudioPcm5122Board::setAudioPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t mclkPin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
    _pins.mclkPin = mclkPin;
}

void NiusAudioPcm5122Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioPcm5122Board::useWire(TwoWire &wire) {
    _wire = &wire;
}

void NiusAudioPcm5122Board::useHardwareMode() {
    _hardwareMode = true;
}

void NiusAudioPcm5122Board::useI2cMode() {
    _hardwareMode = false;
}

void NiusAudioPcm5122Board::useI2sFormat() {
    _serialFormat = FormatI2S;
}

void NiusAudioPcm5122Board::useLeftJustifiedFormat() {
    _serialFormat = FormatLeftJustified;
}

void NiusAudioPcm5122Board::useRightJustifiedFormat() {
    _serialFormat = FormatRightJustified;
}

void NiusAudioPcm5122Board::useTdmFormat() {
    _serialFormat = FormatTdm;
}

void NiusAudioPcm5122Board::setDefaultTone(uint16_t frequencyHz, uint16_t amplitude) {
    _defaultToneFrequency = frequencyHz;
    _defaultToneAmplitude = amplitude;
}

bool NiusAudioPcm5122Board::setVolumeDb(float leftDb, float rightDb) {
    _leftVolumeDb = leftDb;
    _rightVolumeDb = rightDb;
    if (_hardwareMode || !_controlReady) {
        return true;
    }
    const bool result = writeRegister(kRegVolumeLeft, volumeRegisterValue(leftDb)) && writeRegister(kRegVolumeRight, volumeRegisterValue(rightDb));
    _lastMessage = result ? "PCM5122 volume updated." : "PCM5122 volume update failed.";
    return result;
}

bool NiusAudioPcm5122Board::setMuted(bool enabled) {
    _muted = enabled;
    if (_hardwareMode || !_controlReady) {
        return true;
    }
    const bool result = updateRegisterBits(kRegMute, enabled ? 0x11 : 0x00, 0x11);
    _lastMessage = result ? (enabled ? "PCM5122 muted." : "PCM5122 unmuted.") : "PCM5122 mute update failed.";
    return result;
}

bool NiusAudioPcm5122Board::setDeEmphasisEnabled(bool enabled) {
    _deEmphasisEnabled = enabled;
    if (_hardwareMode || !_controlReady) {
        return true;
    }
    const bool result = updateRegisterBits(kRegDeemphasis, enabled ? 0x10 : 0x00, 0x10);
    _lastMessage = result ? "PCM5122 de-emphasis updated." : "PCM5122 de-emphasis update failed.";
    return result;
}

bool NiusAudioPcm5122Board::setAutoMuteEnabled(bool enabled) {
    _autoMuteEnabled = enabled;
    if (_hardwareMode || !_controlReady) {
        return true;
    }
    const bool result = writeRegister(kRegAutoMute, enabled ? 0x07 : 0x00);
    _lastMessage = result ? "PCM5122 auto mute updated." : "PCM5122 auto mute update failed.";
    return result;
}

bool NiusAudioPcm5122Board::setPllEnabled(bool enabled) {
    _pllEnabled = enabled;
    if (_hardwareMode || !_controlReady) {
        return true;
    }
    const bool result = updateRegisterBits(kRegPll, enabled ? 0x01 : 0x00, 0x01);
    _lastMessage = result ? "PCM5122 PLL state updated." : "PCM5122 PLL state update failed.";
    return result;
}

bool NiusAudioPcm5122Board::begin() {
    applyModePins();
    if (_hardwareMode) {
        _controlReady = true;
        _lastMessage = "PCM5122 hardware mode is ready.";
        return true;
    }

    beginWire();
    if (!probeCodec()) {
        _controlReady = false;
        return false;
    }
    _page = 0xFF;
    _controlReady = applyDefaultControl();
    _lastMessage = _controlReady ? "PCM5122 I2C control is ready." : "PCM5122 I2C control setup failed.";
    return _controlReady;
}

bool NiusAudioPcm5122Board::beginAudio() {
    if (!_controlReady && !begin()) {
        return false;
    }
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "PCM5122 transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioPcm5122Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "PCM5122 transport stopped.";
}

bool NiusAudioPcm5122Board::playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude) {
    if (!_audioReady || frequencyHz == 0 || durationMs == 0) {
        _lastMessage = "PCM5122 transport is not ready or tone parameters are invalid.";
        return false;
    }
    const uint32_t sampleCount = (static_cast<uint32_t>(_format.sampleRate) * durationMs) / 1000UL;
    const uint32_t halfWaveSamples = _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    if (halfWaveSamples == 0) {
        _lastMessage = "PCM5122 tone frequency is too high for the current sample rate.";
        return false;
    }
    int16_t buffer[96];
    uint32_t written = 0;
    while (written < sampleCount) {
        size_t chunk = sampleCount - written;
        if (chunk > (sizeof(buffer) / sizeof(buffer[0]))) {
            chunk = sizeof(buffer) / sizeof(buffer[0]);
        }
        for (size_t i = 0; i < chunk; ++i) {
            const uint32_t waveIndex = (written + i) / halfWaveSamples;
            buffer[i] = (waveIndex % 2U == 0U) ? static_cast<int16_t>(amplitude) : static_cast<int16_t>(-amplitude);
        }
        if (writeSamples(buffer, chunk) != chunk) {
            _lastMessage = "PCM5122 tone playback stopped before completion.";
            return false;
        }
        written += chunk;
    }
    _lastMessage = "PCM5122 tone playback completed.";
    return true;
}

bool NiusAudioPcm5122Board::playDefaultTone(uint16_t durationMs) {
    return playTone(_defaultToneFrequency, durationMs, _defaultToneAmplitude);
}

size_t NiusAudioPcm5122Board::writeSamples(const int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::writeMonoSamples(samples, sampleCount) : 0;
}

bool NiusAudioPcm5122Board::controlReady() const {
    return _controlReady;
}

bool NiusAudioPcm5122Board::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioPcm5122Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioPcm5122Board::format() const {
    return _format;
}

const char *NiusAudioPcm5122Board::lastMessage() const {
    return _lastMessage;
}

bool NiusAudioPcm5122Board::probeCodec() {
    _wire->beginTransmission(_address);
    if (_wire->endTransmission() != 0) {
        _lastMessage = "PCM5122 did not respond on I2C.";
        return false;
    }
    _lastMessage = "PCM5122 responded on I2C.";
    return true;
}

void NiusAudioPcm5122Board::beginWire() {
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

void NiusAudioPcm5122Board::applyModePins() {
    if (_mode1Pin >= 0) {
        pinMode(_mode1Pin, OUTPUT);
        digitalWrite(_mode1Pin, _hardwareMode ? LOW : HIGH);
    }
    if (_mode2Pin >= 0) {
        pinMode(_mode2Pin, OUTPUT);
        digitalWrite(_mode2Pin, _hardwareMode ? LOW : HIGH);
    }
}

bool NiusAudioPcm5122Board::selectPage(uint8_t page) {
    if (_page == page) {
        return true;
    }
    if (!writeRegister(kRegPageSelect, page)) {
        return false;
    }
    _page = page;
    return true;
}

bool NiusAudioPcm5122Board::writeRegister(uint8_t reg, uint8_t value) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    _wire->write(value);
    return _wire->endTransmission() == 0;
}

bool NiusAudioPcm5122Board::updateRegisterBits(uint8_t reg, uint8_t value, uint8_t mask) {
    _wire->beginTransmission(_address);
    _wire->write(reg);
    if (_wire->endTransmission(false) != 0) {
        return false;
    }
    if (_wire->requestFrom(static_cast<int>(_address), 1) != 1) {
        return false;
    }
    uint8_t current = static_cast<uint8_t>(_wire->read());
    current = static_cast<uint8_t>((current & static_cast<uint8_t>(~mask)) | (value & mask));
    return writeRegister(reg, current);
}

bool NiusAudioPcm5122Board::applyDefaultControl() {
    return selectPage(0)
        && updateRegisterBits(kRegStandby, 0x00, 0x11)
        && updateRegisterBits(kRegReset, 0x01, 0x01)
        && updateRegisterBits(kRegReset, 0x10, 0x10)
        && writeRegister(kRegErrorDetect, 0x7C)
        && updateRegisterBits(kRegPll, _pllEnabled ? 0x01 : 0x00, 0x01)
        && writeRegister(kRegPllRef, 0x10)
        && writeRegister(kRegDacClockSource, _pllEnabled ? 0x10 : 0x00)
        && writeRegister(kRegI2sConfig, static_cast<uint8_t>((serialFormatBits() << 4) | wordLengthBits()))
        && writeRegister(kRegAutoMute, _autoMuteEnabled ? 0x07 : 0x00)
        && updateRegisterBits(kRegDeemphasis, _deEmphasisEnabled ? 0x10 : 0x00, 0x10)
        && setMuted(_muted)
        && setVolumeDb(_leftVolumeDb, _rightVolumeDb);
}

uint8_t NiusAudioPcm5122Board::serialFormatBits() const {
    switch (_serialFormat) {
        case FormatTdm:
            return 0x01;
        case FormatRightJustified:
            return 0x02;
        case FormatLeftJustified:
            return 0x03;
        case FormatI2S:
        default:
            return 0x00;
    }
}

uint8_t NiusAudioPcm5122Board::wordLengthBits() const {
    switch (_format.bitsPerSample) {
        case 20:
            return 0x01;
        case 24:
            return 0x02;
        case 32:
            return 0x03;
        case 16:
        default:
            return 0x00;
    }
}

uint8_t NiusAudioPcm5122Board::volumeRegisterValue(float db) const {
    if (db > 24.0f) {
        db = 24.0f;
    }
    if (db < -103.5f) {
        db = -103.5f;
    }
    const float raw = (24.0f - db) / 0.5f;
    uint8_t reg = static_cast<uint8_t>(raw);
    return reg;
}
