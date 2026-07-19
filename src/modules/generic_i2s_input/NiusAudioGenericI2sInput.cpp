#include "NiusAudioGenericI2sInput.h"

#include "../../core/NiusAudioMath.h"

NiusAudioGenericI2sInput::NiusAudioGenericI2sInput()
    : _audioReady(false), _lastMessage("Not started.") {}

void NiusAudioGenericI2sInput::setPins(int8_t bclkPin, int8_t wsPin,
                                      int8_t doutPin, int8_t mclkPin,
                                      int8_t enablePin) {
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.doutPin = doutPin;
    _pins.mclkPin = mclkPin;
    _pins.sdPin = enablePin;
    _pins.dinPin = -1;
}

void NiusAudioGenericI2sInput::setFormat(uint32_t sampleRate,
                                        uint8_t bitsPerSample,
                                        uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

bool NiusAudioGenericI2sInput::begin() {
    if (_pins.sdPin >= 0) {
        pinMode(_pins.sdPin, OUTPUT);
        digitalWrite(_pins.sdPin, HIGH);
    }
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "Generic I2S input is ready."
                               : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioGenericI2sInput::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    if (_pins.sdPin >= 0) {
        digitalWrite(_pins.sdPin, LOW);
    }
    _lastMessage = "Generic I2S input stopped.";
}

size_t NiusAudioGenericI2sInput::readSamples(int16_t *samples,
                                            size_t sampleCount) {
    if (!_audioReady || samples == NULL || sampleCount == 0) {
        _lastMessage = "Generic I2S input is not ready.";
        return 0;
    }
    const size_t read = NiusAudioBackend::readMonoSamples(samples, sampleCount);
    _lastMessage = read == sampleCount ? "Generic I2S input frame completed."
                                       : "Generic I2S input returned a partial frame.";
    return read;
}

uint16_t NiusAudioGenericI2sInput::captureAverageLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        return 0;
    }
    int16_t frame[64];
    uint32_t total = 0;
    size_t completed = 0;
    while (completed < sampleCount) {
        size_t count = sampleCount - completed;
        if (count > (sizeof(frame) / sizeof(frame[0]))) {
            count = sizeof(frame) / sizeof(frame[0]);
        }
        const size_t actual = readSamples(frame, count);
        for (size_t index = 0; index < actual; ++index) {
            const uint32_t magnitude = niusAudioPcmMagnitude(frame[index]);
            total = magnitude > UINT32_MAX - total ? UINT32_MAX
                                                    : total + magnitude;
        }
        completed += actual;
        if (actual != count) {
            break;
        }
    }
    return completed == 0
               ? 0
               : static_cast<uint16_t>(total / static_cast<uint32_t>(completed));
}

uint16_t NiusAudioGenericI2sInput::capturePeakLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        return 0;
    }
    int16_t frame[64];
    uint16_t peak = 0;
    size_t completed = 0;
    while (completed < sampleCount) {
        size_t count = sampleCount - completed;
        if (count > (sizeof(frame) / sizeof(frame[0]))) {
            count = sizeof(frame) / sizeof(frame[0]);
        }
        const size_t actual = readSamples(frame, count);
        for (size_t index = 0; index < actual; ++index) {
            const uint16_t magnitude = niusAudioPcmMagnitude(frame[index]);
            if (magnitude > peak) {
                peak = magnitude;
            }
        }
        completed += actual;
        if (actual != count) {
            break;
        }
    }
    return peak;
}

bool NiusAudioGenericI2sInput::audioReady() const {
    return _audioReady;
}

const NiusAudioPins &NiusAudioGenericI2sInput::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioGenericI2sInput::format() const {
    return _format;
}

const char *NiusAudioGenericI2sInput::lastMessage() const {
    return _lastMessage;
}
