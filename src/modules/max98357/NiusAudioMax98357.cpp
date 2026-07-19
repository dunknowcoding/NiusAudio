#include "NiusAudioMax98357.h"

NiusAudioMax98357Board::NiusAudioMax98357Board()
    : _defaultToneFrequency(440), _defaultToneAmplitude(12000), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioMax98357Board::useDefaultPins() {
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.dinPin = 11;
    _pins.sdPin = -1;
    _pins.mclkPin = -1;
    _pins.doutPin = -1;
}

void NiusAudioMax98357Board::setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t sdPin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
    _pins.sdPin = sdPin;
}

void NiusAudioMax98357Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioMax98357Board::setDefaultTone(uint16_t frequencyHz, uint16_t amplitude) {
    _defaultToneFrequency = frequencyHz;
    _defaultToneAmplitude = amplitude;
}

void NiusAudioMax98357Board::setEnabled(bool enabled) {
    if (_pins.sdPin >= 0) {
        pinMode(_pins.sdPin, OUTPUT);
        digitalWrite(_pins.sdPin, enabled ? HIGH : LOW);
    }
}

bool NiusAudioMax98357Board::begin() {
    enableBoardPower();
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "MAX98357 transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioMax98357Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "MAX98357 transport stopped.";
}

bool NiusAudioMax98357Board::playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude) {
    if (!_audioReady || frequencyHz == 0 || durationMs == 0) {
        _lastMessage = "MAX98357 transport is not ready or tone parameters are invalid.";
        return false;
    }

    const uint32_t sampleCount = (static_cast<uint32_t>(_format.sampleRate) * durationMs) / 1000UL;
    int16_t buffer[96];
    uint32_t written = 0;
    const uint32_t halfWaveSamples = _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    if (halfWaveSamples == 0) {
        _lastMessage = "MAX98357 tone frequency is too high for the current sample rate.";
        return false;
    }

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
            _lastMessage = "MAX98357 tone playback stopped before completion.";
            return false;
        }
        written += chunk;
    }

    _lastMessage = "MAX98357 tone playback completed.";
    return true;
}

bool NiusAudioMax98357Board::playDefaultTone(uint16_t durationMs) {
    return playTone(_defaultToneFrequency, durationMs, _defaultToneAmplitude);
}

size_t NiusAudioMax98357Board::writeSamples(const int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::writeMonoSamples(samples, sampleCount) : 0;
}

bool NiusAudioMax98357Board::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioMax98357Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioMax98357Board::format() const {
    return _format;
}

const char *NiusAudioMax98357Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioMax98357Board::enableBoardPower() {
    if (_pins.sdPin >= 0) {
        pinMode(_pins.sdPin, OUTPUT);
        digitalWrite(_pins.sdPin, HIGH);
    }
}
