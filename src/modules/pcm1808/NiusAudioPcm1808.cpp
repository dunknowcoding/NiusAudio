#include "NiusAudioPcm1808.h"

#include "../../core/NiusAudioMath.h"

NiusAudioPcm1808Board::NiusAudioPcm1808Board()
    : _formatPin0(-1), _formatPin1(-1), _leftJustified(false), _poweredDown(false), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioPcm1808Board::useDefaultPins() {
    _pins.mclkPin = 10;
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.doutPin = 12;
    _pins.dinPin = -1;
    _pins.powerPin = -1;
    _formatPin0 = -1;
    _formatPin1 = -1;
}

void NiusAudioPcm1808Board::setPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin, int8_t pdwnPin, int8_t fmt0Pin, int8_t fmt1Pin) {
    _pins.mclkPin = mclkPin;
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.doutPin = doutPin;
    _pins.powerPin = pdwnPin;
    _formatPin0 = fmt0Pin;
    _formatPin1 = fmt1Pin;
}

void NiusAudioPcm1808Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioPcm1808Board::useI2sFormat() {
    _leftJustified = false;
}

void NiusAudioPcm1808Board::useLeftJustifiedFormat() {
    _leftJustified = true;
}

void NiusAudioPcm1808Board::setPoweredDown(bool enabled) {
    _poweredDown = enabled;
    if (_pins.powerPin >= 0) {
        pinMode(_pins.powerPin, OUTPUT);
        digitalWrite(_pins.powerPin, enabled ? LOW : HIGH);
    }
}

bool NiusAudioPcm1808Board::begin() {
    enableBoardPower();
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "PCM1808 transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioPcm1808Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "PCM1808 transport stopped.";
}

size_t NiusAudioPcm1808Board::readSamples(int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::readMonoSamples(samples, sampleCount) : 0;
}

uint16_t NiusAudioPcm1808Board::captureAverageLevel(size_t sampleCount) {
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

uint16_t NiusAudioPcm1808Board::capturePeakLevel(size_t sampleCount) {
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

bool NiusAudioPcm1808Board::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioPcm1808Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioPcm1808Board::format() const {
    return _format;
}

const char *NiusAudioPcm1808Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioPcm1808Board::enableBoardPower() {
    if (_pins.powerPin >= 0) {
        pinMode(_pins.powerPin, OUTPUT);
        digitalWrite(_pins.powerPin, _poweredDown ? LOW : HIGH);
    }
    if (_formatPin0 >= 0) {
        pinMode(_formatPin0, OUTPUT);
        digitalWrite(_formatPin0, _leftJustified ? LOW : LOW);
    }
    if (_formatPin1 >= 0) {
        pinMode(_formatPin1, OUTPUT);
        digitalWrite(_formatPin1, _leftJustified ? HIGH : LOW);
    }
}
