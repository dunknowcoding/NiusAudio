#include "NiusAudioWeActEs8311.h"

#include "../../core/NiusAudioBackend.h"
#include "../../core/NiusAudioMath.h"

NiusAudioWeActEs8311Board::NiusAudioWeActEs8311Board()
    : _wire(&Wire), _codecControlReady(false), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioWeActEs8311Board::useDefaultPins() {
    _pins.sdPin = 3;
    _pins.sdaPin = 8;
    _pins.sclPin = 9;
    _pins.mclkPin = 10;
    _pins.bclkPin = 14;
    _pins.doutPin = 12;
    _pins.wsPin = 13;
    _pins.dinPin = 11;
}

void NiusAudioWeActEs8311Board::setControlPins(int8_t sdPin, int8_t sdaPin, int8_t sclPin, int8_t mclkPin) {
    _pins.sdPin = sdPin;
    _pins.sdaPin = sdaPin;
    _pins.sclPin = sclPin;
    _pins.mclkPin = mclkPin;
}

void NiusAudioWeActEs8311Board::setAudioPins(int8_t bclkPin, int8_t doutPin, int8_t wsPin, int8_t dinPin) {
    _pins.bclkPin = bclkPin;
    _pins.doutPin = doutPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
}

void NiusAudioWeActEs8311Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioWeActEs8311Board::setCodecAddress(uint8_t address) {
    _codec.setAddress(address);
}

void NiusAudioWeActEs8311Board::useWire(TwoWire &wire) {
    _wire = &wire;
}

bool NiusAudioWeActEs8311Board::begin() {
    enableBoardPower();
    beginWire();

    _codec.useBitClockAsMasterClock(_pins.mclkPin < 0);
    _codecControlReady = _codec.beginControl(*_wire, _format);
    if (_codecControlReady) {
        _lastMessage = _codec.lastMessage();
        return true;
    }

    _lastMessage = _codec.lastMessage();
    return false;
}

bool NiusAudioWeActEs8311Board::beginAudio() {
    if (!_codecControlReady && !begin()) {
        return false;
    }

    _audioReady = NiusAudioBackend::beginAudio(
        _pins, _format, _pins.mclkPin < 0);
    if (_audioReady) {
        _lastMessage = "Audio transport is ready.";
        return true;
    }

    _lastMessage = NiusAudioBackend::backendStatus();
    return false;
}

void NiusAudioWeActEs8311Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "Audio transport stopped.";
}

bool NiusAudioWeActEs8311Board::canPlay() const {
    return NiusAudioBackend::supportsPlayback();
}

bool NiusAudioWeActEs8311Board::canRecord() const {
    return NiusAudioBackend::supportsRecording();
}

bool NiusAudioWeActEs8311Board::codecControlReady() const {
    return _codecControlReady;
}

bool NiusAudioWeActEs8311Board::audioReady() const {
    return _audioReady;
}

size_t NiusAudioWeActEs8311Board::writeSamples(const int16_t *samples, size_t sampleCount) {
    if (!_audioReady) {
        _lastMessage = "Audio transport is not ready.";
        return 0;
    }
    return NiusAudioBackend::writeMonoSamples(samples, sampleCount);
}

size_t NiusAudioWeActEs8311Board::readSamples(int16_t *samples, size_t sampleCount) {
    if (!_audioReady) {
        _lastMessage = "Audio transport is not ready.";
        return 0;
    }
    return NiusAudioBackend::readMonoSamples(samples, sampleCount);
}

bool NiusAudioWeActEs8311Board::setOutputVolume(uint8_t percent) {
    if (!_codecControlReady) {
        _lastMessage = "Codec control is not ready.";
        return false;
    }
    const bool result = _codec.setOutputVolume(*_wire, percent);
    _lastMessage = _codec.lastMessage();
    return result;
}

bool NiusAudioWeActEs8311Board::setMuted(bool enabled) {
    if (!_codecControlReady) {
        _lastMessage = "Codec control is not ready.";
        return false;
    }
    const bool result = _codec.setMute(*_wire, enabled);
    _lastMessage = _codec.lastMessage();
    return result;
}

bool NiusAudioWeActEs8311Board::setMicrophoneGainLevel(uint8_t level) {
    if (!_codecControlReady) {
        _lastMessage = "Codec control is not ready.";
        return false;
    }
    const bool result = _codec.setMicrophoneGainLevel(*_wire, level);
    _lastMessage = _codec.lastMessage();
    return result;
}

uint16_t NiusAudioWeActEs8311Board::captureAverageLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        _lastMessage = "Audio transport is not ready.";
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

uint16_t NiusAudioWeActEs8311Board::capturePeakLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        _lastMessage = "Audio transport is not ready.";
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

bool NiusAudioWeActEs8311Board::playTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude) {
    if (!_audioReady) {
        _lastMessage = "Audio transport is not ready.";
        return false;
    }
    if (frequencyHz == 0 || durationMs == 0) {
        _lastMessage = "Tone parameters are invalid.";
        return false;
    }

    const uint32_t sampleCount = (static_cast<uint32_t>(_format.sampleRate) * durationMs) / 1000UL;
    if (sampleCount == 0) {
        _lastMessage = "Tone duration is too short for the current sample rate.";
        return false;
    }

    int16_t buffer[96];
    uint32_t written = 0;
    const uint32_t halfWaveSamples = _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    if (halfWaveSamples == 0) {
        _lastMessage = "Tone frequency is too high for the current sample rate.";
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

        const size_t chunkWritten = writeSamples(buffer, chunk);
        if (chunkWritten != chunk) {
            _lastMessage = "Tone playback stopped before completion.";
            return false;
        }

        written += chunkWritten;
    }

    _lastMessage = "Tone playback completed.";
    return true;
}

bool NiusAudioWeActEs8311Board::playAndCaptureTone(uint16_t frequencyHz, uint16_t durationMs, uint16_t amplitude, uint16_t *averageLevel, uint16_t *peakLevel) {
    if (!playTone(frequencyHz, durationMs, amplitude)) {
        return false;
    }
    if (averageLevel == nullptr && peakLevel == nullptr) {
        return true;
    }
    if (!niusAudioCaptureToneLevels(
            [this](int16_t *buffer, size_t count) { return readSamples(buffer, count); },
            averageLevel, peakLevel)) {
        _lastMessage = "Tone playback completed, but microphone capture was incomplete.";
        return false;
    }
    _lastMessage = "Tone playback and capture completed.";
    return true;
}

const NiusAudioPins &NiusAudioWeActEs8311Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioWeActEs8311Board::format() const {
    return _format;
}

const char *NiusAudioWeActEs8311Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioWeActEs8311Board::beginWire() {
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

void NiusAudioWeActEs8311Board::enableBoardPower() {
    if (_pins.sdPin >= 0) {
        pinMode(_pins.sdPin, OUTPUT);
        digitalWrite(_pins.sdPin, HIGH);
    }
}
