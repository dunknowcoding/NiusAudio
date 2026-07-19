#include "NiusAudioPt8211.h"

NiusAudioPt8211Board::NiusAudioPt8211Board()
    : _defaultToneFrequency(440), _defaultToneAmplitude(12000), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioPt8211Board::useDefaultPins() {
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.dinPin = 11;
    _pins.mclkPin = -1;
    _pins.doutPin = -1;
}

void NiusAudioPt8211Board::setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
}

void NiusAudioPt8211Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioPt8211Board::setDefaultTone(uint16_t frequencyHz, uint16_t amplitude) {
    _defaultToneFrequency = frequencyHz;
    _defaultToneAmplitude = amplitude;
}

bool NiusAudioPt8211Board::begin() {
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "PT8211 transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioPt8211Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "PT8211 transport stopped.";
}

bool NiusAudioPt8211Board::playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude) {
    if (!_audioReady || frequencyHz == 0 || durationMs == 0) {
        _lastMessage = "PT8211 transport is not ready or tone parameters are invalid.";
        return false;
    }

    const uint32_t sampleCount = (static_cast<uint32_t>(_format.sampleRate) * durationMs) / 1000UL;
    const uint32_t halfWaveSamples = _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    if (halfWaveSamples == 0) {
        _lastMessage = "PT8211 tone frequency is too high for the current sample rate.";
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
            _lastMessage = "PT8211 tone playback stopped before completion.";
            return false;
        }
        written += chunk;
    }

    _lastMessage = "PT8211 tone playback completed.";
    return true;
}

bool NiusAudioPt8211Board::playDefaultTone(uint16_t durationMs) {
    return playTone(_defaultToneFrequency, durationMs, _defaultToneAmplitude);
}

size_t NiusAudioPt8211Board::writeSamples(const int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::writeMonoSamples(samples, sampleCount) : 0;
}

bool NiusAudioPt8211Board::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioPt8211Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioPt8211Board::format() const {
    return _format;
}

const char *NiusAudioPt8211Board::lastMessage() const {
    return _lastMessage;
}
