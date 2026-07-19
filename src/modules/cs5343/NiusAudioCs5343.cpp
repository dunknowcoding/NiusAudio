#include "NiusAudioCs5343.h"

#include "../../core/NiusAudioMath.h"

NiusAudioCs5343Board::NiusAudioCs5343Board()
    : _powered(true), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioCs5343Board::useDefaultPins() {
    _pins.mclkPin = 10;
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.doutPin = 12;
    _pins.powerPin = -1;
}

void NiusAudioCs5343Board::setPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin, int8_t powerPin) {
    _pins.mclkPin = mclkPin;
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.doutPin = doutPin;
    _pins.powerPin = powerPin;
}

void NiusAudioCs5343Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioCs5343Board::setPowered(bool enabled) {
    _powered = enabled;
    applyPowerState();
    _lastMessage = enabled ? "CS5343 power enabled." : "CS5343 power disabled.";
}

bool NiusAudioCs5343Board::begin() {
    applyPowerState();
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "CS5343 transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioCs5343Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "CS5343 transport stopped.";
}

size_t NiusAudioCs5343Board::readSamples(int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::readMonoSamples(samples, sampleCount) : 0;
}

uint16_t NiusAudioCs5343Board::captureAverageLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        return 0;
    }
    int16_t buffer[64];
    uint32_t total = 0;
    size_t processed = 0;
    while (processed < sampleCount) {
        size_t chunk = sampleCount - processed;
        if (chunk > (sizeof(buffer) / sizeof(buffer[0]))) {
            chunk = sizeof(buffer) / sizeof(buffer[0]);
        }
        const size_t actual = readSamples(buffer, chunk);
        if (actual == 0) {
            break;
        }
        for (size_t i = 0; i < actual; ++i) {
            total += niusAudioPcmMagnitude(buffer[i]);
        }
        processed += actual;
        if (actual != chunk) {
            break;
        }
    }
    return processed == 0 ? 0 : static_cast<uint16_t>(total / processed);
}

uint16_t NiusAudioCs5343Board::capturePeakLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        return 0;
    }
    int16_t buffer[64];
    uint16_t peak = 0;
    size_t processed = 0;
    while (processed < sampleCount) {
        size_t chunk = sampleCount - processed;
        if (chunk > (sizeof(buffer) / sizeof(buffer[0]))) {
            chunk = sizeof(buffer) / sizeof(buffer[0]);
        }
        const size_t actual = readSamples(buffer, chunk);
        if (actual == 0) {
            break;
        }
        for (size_t i = 0; i < actual; ++i) {
            const uint16_t level = niusAudioPcmMagnitude(buffer[i]);
            if (level > peak) {
                peak = level;
            }
        }
        processed += actual;
        if (actual != chunk) {
            break;
        }
    }
    return peak;
}

bool NiusAudioCs5343Board::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioCs5343Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioCs5343Board::format() const {
    return _format;
}

const char *NiusAudioCs5343Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioCs5343Board::applyPowerState() {
    if (_pins.powerPin >= 0) {
        pinMode(_pins.powerPin, OUTPUT);
        digitalWrite(_pins.powerPin, _powered ? HIGH : LOW);
    }
}
