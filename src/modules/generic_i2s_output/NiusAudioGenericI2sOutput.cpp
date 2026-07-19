#include "NiusAudioGenericI2sOutput.h"

NiusAudioGenericI2sOutput::NiusAudioGenericI2sOutput()
    : _audioReady(false), _lastMessage("Not started.") {}

void NiusAudioGenericI2sOutput::setPins(int8_t bclkPin, int8_t wsPin,
                                       int8_t dinPin, int8_t mclkPin,
                                       int8_t enablePin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.dinPin = dinPin;
    _pins.mclkPin = mclkPin;
    _pins.sdPin = enablePin;
    _pins.doutPin = -1;
}

void NiusAudioGenericI2sOutput::setFormat(uint32_t sampleRate,
                                         uint8_t bitsPerSample,
                                         uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

bool NiusAudioGenericI2sOutput::begin() {
    if (_pins.sdPin >= 0) {
        pinMode(_pins.sdPin, OUTPUT);
        digitalWrite(_pins.sdPin, HIGH);
    }
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "Generic I2S output is ready."
                               : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioGenericI2sOutput::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    if (_pins.sdPin >= 0) {
        digitalWrite(_pins.sdPin, LOW);
    }
    _lastMessage = "Generic I2S output stopped.";
}

bool NiusAudioGenericI2sOutput::writeSamples(const int16_t *samples,
                                            size_t sampleCount) {
    if (!_audioReady || samples == NULL || sampleCount == 0) {
        _lastMessage = "Generic I2S output is not ready.";
        return false;
    }
    if (NiusAudioBackend::writeMonoSamples(samples, sampleCount) != sampleCount) {
        _lastMessage = "Generic I2S output accepted a partial frame.";
        return false;
    }
    _lastMessage = "Generic I2S output frame completed.";
    return true;
}

bool NiusAudioGenericI2sOutput::playTone(uint16_t frequencyHz,
                                        uint16_t durationMs,
                                        uint16_t amplitude) {
    if (!_audioReady || frequencyHz == 0 || durationMs == 0 ||
        amplitude > 32767U) {
        _lastMessage = "Generic I2S tone parameters are invalid.";
        return false;
    }
    const uint32_t halfWave =
        _format.sampleRate / (static_cast<uint32_t>(frequencyHz) * 2UL);
    const uint32_t sampleCount =
        (_format.sampleRate * static_cast<uint32_t>(durationMs)) / 1000UL;
    if (halfWave == 0 || sampleCount == 0) {
        _lastMessage = "Generic I2S tone is outside the configured format.";
        return false;
    }
    int16_t frame[96];
    uint32_t offset = 0;
    while (offset < sampleCount) {
        size_t count = sampleCount - offset;
        if (count > (sizeof(frame) / sizeof(frame[0]))) {
            count = sizeof(frame) / sizeof(frame[0]);
        }
        for (size_t index = 0; index < count; ++index) {
            const bool high = (((offset + index) / halfWave) & 1U) == 0U;
            frame[index] = high ? static_cast<int16_t>(amplitude)
                                : -static_cast<int16_t>(amplitude);
        }
        if (!writeSamples(frame, count)) {
            return false;
        }
        offset += count;
    }
    _lastMessage = "Generic I2S tone completed.";
    return true;
}

bool NiusAudioGenericI2sOutput::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioGenericI2sOutput::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioGenericI2sOutput::format() const {
    return _format;
}

const char *NiusAudioGenericI2sOutput::lastMessage() const {
    return _lastMessage;
}
