#include "NiusAudioUda1334a.h"

NiusAudioUda1334aBoard::NiusAudioUda1334aBoard()
    : _formatPin0(-1), _formatPin1(-1), _deEmphasisPin(-1), _useI2sFormat(true), _deEmphasisEnabled(false), _defaultToneFrequency(440), _defaultToneAmplitude(12000), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioUda1334aBoard::useDefaultPins() {
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.dinPin = 11;
    _pins.mclkPin = -1;
    _pins.doutPin = -1;
}

void NiusAudioUda1334aBoard::setPins(int8_t bclkPin, int8_t wsPin, int8_t dinPin, int8_t formatPin0, int8_t formatPin1, int8_t deEmphasisPin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
    _formatPin0 = formatPin0;
    _formatPin1 = formatPin1;
    _deEmphasisPin = deEmphasisPin;
}

void NiusAudioUda1334aBoard::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioUda1334aBoard::useI2sFormat() {
    _useI2sFormat = true;
}

void NiusAudioUda1334aBoard::useLeftJustifiedFormat() {
    _useI2sFormat = false;
}

void NiusAudioUda1334aBoard::setDeEmphasisEnabled(bool enabled) {
    _deEmphasisEnabled = enabled;
}

void NiusAudioUda1334aBoard::setDefaultTone(uint16_t frequencyHz, uint16_t amplitude) {
    _defaultToneFrequency = frequencyHz;
    _defaultToneAmplitude = amplitude;
}

bool NiusAudioUda1334aBoard::begin() {
    applyBoardMode();
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "UDA1334A transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioUda1334aBoard::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "UDA1334A transport stopped.";
}

bool NiusAudioUda1334aBoard::playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude) {
    if (!_audioReady || frequencyHz == 0 || durationMs == 0) {
        _lastMessage = "UDA1334A transport is not ready or tone parameters are invalid.";
        return false;
    }
    const uint32_t sampleCount = (static_cast<uint32_t>(_format.sampleRate) * durationMs) / 1000UL;
    const uint32_t halfWaveSamples = _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    if (halfWaveSamples == 0) {
        _lastMessage = "UDA1334A tone frequency is too high for the current sample rate.";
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
            _lastMessage = "UDA1334A tone playback stopped before completion.";
            return false;
        }
        written += chunk;
    }
    _lastMessage = "UDA1334A tone playback completed.";
    return true;
}

bool NiusAudioUda1334aBoard::playDefaultTone(uint16_t durationMs) {
    return playTone(_defaultToneFrequency, durationMs, _defaultToneAmplitude);
}

size_t NiusAudioUda1334aBoard::writeSamples(const int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::writeMonoSamples(samples, sampleCount) : 0;
}

bool NiusAudioUda1334aBoard::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioUda1334aBoard::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioUda1334aBoard::format() const {
    return _format;
}

const char *NiusAudioUda1334aBoard::lastMessage() const {
    return _lastMessage;
}

void NiusAudioUda1334aBoard::applyBoardMode() {
    if (_formatPin0 >= 0) {
        pinMode(_formatPin0, OUTPUT);
        digitalWrite(_formatPin0, _useI2sFormat ? LOW : HIGH);
    }
    if (_formatPin1 >= 0) {
        pinMode(_formatPin1, OUTPUT);
        digitalWrite(_formatPin1, LOW);
    }
    if (_deEmphasisPin >= 0) {
        pinMode(_deEmphasisPin, OUTPUT);
        digitalWrite(_deEmphasisPin, _deEmphasisEnabled ? HIGH : LOW);
    }
}
