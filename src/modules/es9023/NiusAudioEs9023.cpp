#include "NiusAudioEs9023.h"

NiusAudioEs9023Board::NiusAudioEs9023Board()
    : _defaultToneFrequency(440), _defaultToneAmplitude(12000), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioEs9023Board::useDefaultPins() {
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.dinPin = 11;
    _pins.mclkPin = 10;
    _pins.doutPin = -1;
}

void NiusAudioEs9023Board::setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t mclkPin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
    _pins.mclkPin = mclkPin;
}

void NiusAudioEs9023Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioEs9023Board::setDefaultTone(uint16_t frequencyHz, uint16_t amplitude) {
    _defaultToneFrequency = frequencyHz;
    _defaultToneAmplitude = amplitude;
}

bool NiusAudioEs9023Board::begin() {
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "ES9023 transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioEs9023Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "ES9023 transport stopped.";
}

bool NiusAudioEs9023Board::playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude) {
    if (!_audioReady || frequencyHz == 0 || durationMs == 0) {
        _lastMessage = "ES9023 transport is not ready or tone parameters are invalid.";
        return false;
    }
    const uint32_t sampleCount = (static_cast<uint32_t>(_format.sampleRate) * durationMs) / 1000UL;
    const uint32_t halfWaveSamples = _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    if (halfWaveSamples == 0) {
        _lastMessage = "ES9023 tone frequency is too high for the current sample rate.";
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
            _lastMessage = "ES9023 tone playback stopped before completion.";
            return false;
        }
        written += chunk;
    }
    _lastMessage = "ES9023 tone playback completed.";
    return true;
}

bool NiusAudioEs9023Board::playDefaultTone(uint16_t durationMs) {
    return playTone(_defaultToneFrequency, durationMs, _defaultToneAmplitude);
}

size_t NiusAudioEs9023Board::writeSamples(const int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::writeMonoSamples(samples, sampleCount) : 0;
}

bool NiusAudioEs9023Board::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioEs9023Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioEs9023Board::format() const {
    return _format;
}

const char *NiusAudioEs9023Board::lastMessage() const {
    return _lastMessage;
}
