#ifndef NIUS_AUDIO_DIGITAL_MIC_BASE_H
#define NIUS_AUDIO_DIGITAL_MIC_BASE_H

#include "NiusAudioBackend.h"
#include "NiusAudioMath.h"

class NiusAudioDigitalMicBase {
public:
    explicit NiusAudioDigitalMicBase(const char *moduleName)
        : _moduleName(moduleName),
          _leftRightPin(-1),
          _rightChannel(false),
          _audioReady(false),
          _lastMessage("Not started.") {}

    // Set the I2S pins and optional left/right channel select pin.
    void setPins(int8_t sckPin, int8_t wsPin, int8_t sdPin, int8_t leftRightPin = -1) {
        _pins.bclkPin = sckPin;
        _pins.wsPin = wsPin;
        _pins.doutPin = sdPin;
        _leftRightPin = leftRightPin;
    }

    // Choose the capture format. Most retail I2S microphone modules work well
    // with 16 kHz or 22.05 kHz and 16-bit samples for simple Arduino sketches.
    void setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount = 1) {
        _format.sampleRate = sampleRate;
        _format.bitsPerSample = bitsPerSample;
        _format.channelCount = channelCount;
    }

    // Update the optional pin that selects whether the microphone drives the
    // left or right slot of the I2S frame.
    void setChannelPin(int8_t leftRightPin) {
        _leftRightPin = leftRightPin;
    }

    // Route the microphone into the left I2S slot.
    void useLeftChannel() {
        _rightChannel = false;
    }

    // Route the microphone into the right I2S slot.
    void useRightChannel() {
        _rightChannel = true;
    }

    // Start the transport layer after pins, slot selection, and format are set.
    bool begin() {
        selectChannel(_rightChannel);
        _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
        _lastMessage = _audioReady ? "Digital microphone transport is ready." : NiusAudioBackend::backendStatus();
        return _audioReady;
    }

    // Stop the transport layer and release the shared backend.
    void endAudio() {
        NiusAudioBackend::endAudio();
        _audioReady = false;
        _lastMessage = "Digital microphone transport stopped.";
    }

    // Read raw signed PCM samples into the caller-provided buffer.
    size_t readSamples(int16_t *samples, size_t sampleCount) {
        if (!_audioReady) {
            _lastMessage = "Digital microphone transport is not ready.";
            return 0;
        }
        return NiusAudioBackend::readMonoSamples(samples, sampleCount);
    }

    // Capture a short window and return the average absolute signal level.
    uint16_t captureAverageLevel(size_t sampleCount = 128) {
        if (!_audioReady || sampleCount == 0) {
            _lastMessage = "Digital microphone transport is not ready.";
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

        if (processed == 0) {
            return 0;
        }
        return static_cast<uint16_t>(total / processed);
    }

    // Capture a short window and return the highest absolute signal level.
    uint16_t capturePeakLevel(size_t sampleCount = 128) {
        if (!_audioReady || sampleCount == 0) {
            _lastMessage = "Digital microphone transport is not ready.";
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

    // Returns true when the audio transport is running.
    bool audioReady() const {
        return _audioReady;
    }

    // Current pin assignment.
    const NiusAudioPins &pins() const {
        return _pins;
    }

    // Current sample format.
    const NiusAudioFormat &format() const {
        return _format;
    }

    // Last short status message produced by the driver.
    const char *lastMessage() const {
        return _lastMessage;
    }

protected:
    void setDefaultDigitalMicPins(int8_t sckPin, int8_t wsPin, int8_t sdPin) {
        _pins.bclkPin = sckPin;
        _pins.wsPin = wsPin;
        _pins.doutPin = sdPin;
        _pins.dinPin = -1;
    }

    void setReadyMessage(const char *message) {
        _lastMessage = message;
    }

private:
    void selectChannel(bool rightChannel) {
        if (_leftRightPin >= 0) {
            pinMode(_leftRightPin, OUTPUT);
            digitalWrite(_leftRightPin, rightChannel ? HIGH : LOW);
        }
    }

    const char *_moduleName;

protected:
    NiusAudioPins _pins;
    NiusAudioFormat _format;
    int8_t _leftRightPin;
    bool _rightChannel;
    bool _audioReady;
    const char *_lastMessage;
};

#endif
