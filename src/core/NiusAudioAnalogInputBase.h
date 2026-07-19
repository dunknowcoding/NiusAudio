#ifndef NIUS_AUDIO_ANALOG_INPUT_BASE_H
#define NIUS_AUDIO_ANALOG_INPUT_BASE_H

#include <Arduino.h>

class NiusAudioAnalogInputBase {
public:
    explicit NiusAudioAnalogInputBase(const char *moduleName)
        : _moduleName(moduleName),
          _samplePin(A0),
          _powerPin(-1),
          _centerReading(512),
          _adcMaximum(1023),
          _referenceVoltage(5.0f),
          _sampleWindowMs(20),
          _ready(false),
          _lastMessage("Not started.") {}

    // Select the analog input pin connected to the module output.
    void setSamplePin(int samplePin) {
        _samplePin = samplePin;
    }

    // Optional power or shutdown pin if the module exposes one.
    void setPowerPin(int powerPin) {
        _powerPin = powerPin;
    }

    // Set the ADC reference voltage used when converting readings to volts.
    void setReferenceVoltage(float referenceVoltage) {
        _referenceVoltage = referenceVoltage;
    }

    // Set the maximum ADC reading for the active board.
    void setAdcMaximum(uint16_t adcMaximum) {
        if (adcMaximum > 0) {
            _adcMaximum = adcMaximum;
        }
    }

    // Set the sample window used by peak-to-peak capture.
    void setSampleWindowMs(uint16_t sampleWindowMs) {
        if (sampleWindowMs > 0) {
            _sampleWindowMs = sampleWindowMs;
        }
    }

    // Use a known quiet-level ADC reading as the signal center.
    void setCenterReading(uint16_t centerReading) {
        _centerReading = centerReading;
    }

    // Power the module if needed and prepare the analog input pin.
    bool begin() {
        if (_samplePin < 0) {
            _lastMessage = "Analog input pin is not set.";
            _ready = false;
            return false;
        }

        if (_powerPin >= 0) {
            pinMode(_powerPin, OUTPUT);
            digitalWrite(_powerPin, HIGH);
        }

        pinMode(_samplePin, INPUT);
        _ready = true;
        _lastMessage = "Analog input is ready.";
        return true;
    }

    // Read a single raw ADC sample.
    uint16_t readRaw() {
        return static_cast<uint16_t>(analogRead(_samplePin));
    }

    // Average several quiet samples and store the result as the new center.
    uint16_t calibrateCenter(size_t sampleCount = 64) {
        if (!_ready || sampleCount == 0) {
            _lastMessage = "Analog input is not ready.";
            return _centerReading;
        }

        uint32_t total = 0;
        for (size_t i = 0; i < sampleCount; ++i) {
            total += readRaw();
        }
        _centerReading = static_cast<uint16_t>(total / sampleCount);
        _lastMessage = "Analog center calibrated.";
        return _centerReading;
    }

    // Return the average absolute level around the current center.
    uint16_t captureAverageLevel(size_t sampleCount = 128) {
        if (!_ready || sampleCount == 0) {
            _lastMessage = "Analog input is not ready.";
            return 0;
        }

        uint32_t total = 0;
        for (size_t i = 0; i < sampleCount; ++i) {
            const int32_t delta = static_cast<int32_t>(readRaw()) - static_cast<int32_t>(_centerReading);
            total += static_cast<uint32_t>(delta < 0 ? -delta : delta);
        }
        _lastMessage = "Average analog level captured.";
        return static_cast<uint16_t>(total / sampleCount);
    }

    // Return the peak absolute level around the current center.
    uint16_t capturePeakLevel(size_t sampleCount = 128) {
        if (!_ready || sampleCount == 0) {
            _lastMessage = "Analog input is not ready.";
            return 0;
        }

        uint16_t peak = 0;
        for (size_t i = 0; i < sampleCount; ++i) {
            const int32_t delta = static_cast<int32_t>(readRaw()) - static_cast<int32_t>(_centerReading);
            const uint16_t level = static_cast<uint16_t>(delta < 0 ? -delta : delta);
            if (level > peak) {
                peak = level;
            }
        }
        _lastMessage = "Peak analog level captured.";
        return peak;
    }

    // Measure peak-to-peak swing during the configured sample window.
    uint16_t capturePeakToPeak() {
        if (!_ready) {
            _lastMessage = "Analog input is not ready.";
            return 0;
        }

        unsigned long startMillis = millis();
        uint16_t signalMax = 0;
        uint16_t signalMin = _adcMaximum;

        while ((millis() - startMillis) < _sampleWindowMs) {
            const uint16_t sample = readRaw();
            if (sample <= _adcMaximum) {
                if (sample > signalMax) {
                    signalMax = sample;
                }
                if (sample < signalMin) {
                    signalMin = sample;
                }
            }
        }

        _lastMessage = "Peak-to-peak analog level captured.";
        return signalMax >= signalMin ? static_cast<uint16_t>(signalMax - signalMin) : 0;
    }

    // Convert an ADC delta or peak-to-peak reading to volts.
    float toVolts(uint16_t reading) const {
        if (_adcMaximum == 0) {
            return 0.0f;
        }
        return (static_cast<float>(reading) * _referenceVoltage) / static_cast<float>(_adcMaximum);
    }

    // Current center reading used by level helpers.
    uint16_t centerReading() const {
        return _centerReading;
    }

    // Configured analog input pin.
    int samplePin() const {
        return _samplePin;
    }

    // Returns true when the analog helper is ready to sample.
    bool ready() const {
        return _ready;
    }

    // Last short status string.
    const char *lastMessage() const {
        return _lastMessage;
    }

protected:
    void setModuleMessage(const char *message) {
        _lastMessage = message;
    }

    int _powerPin;

private:
    const char *_moduleName;
    int _samplePin;
    uint16_t _centerReading;
    uint16_t _adcMaximum;
    float _referenceVoltage;
    uint16_t _sampleWindowMs;
    bool _ready;
    const char *_lastMessage;
};

#endif
