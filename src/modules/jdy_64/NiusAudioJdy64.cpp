#include "NiusAudioJdy64.h"

NiusAudioJdy64Board::NiusAudioJdy64Board()
    : _serial(NULL), _resetPin(-1), _powerPin(-1), _playPausePin(-1), _nextPin(-1), _previousPin(-1), _mutePin(-1), _pulseMs(80), _lastMessage("Not started.") {}

void NiusAudioJdy64Board::useSerial(Stream &serial) {
    _serial = &serial;
}

void NiusAudioJdy64Board::setUartControlPins(int resetPin, int powerPin) {
    _resetPin = resetPin;
    _powerPin = powerPin;
}

void NiusAudioJdy64Board::setButtonPins(int playPausePin, int nextPin, int previousPin, int mutePin) {
    _playPausePin = playPausePin;
    _nextPin = nextPin;
    _previousPin = previousPin;
    _mutePin = mutePin;
}

void NiusAudioJdy64Board::setPulseMs(uint16_t pulseMs) {
    if (pulseMs > 0) {
        _pulseMs = pulseMs;
    }
}

bool NiusAudioJdy64Board::begin() {
    const int pins[] = {_resetPin, _powerPin, _playPausePin, _nextPin, _previousPin, _mutePin};
    for (size_t i = 0; i < (sizeof(pins) / sizeof(pins[0])); ++i) {
        if (pins[i] >= 0) {
            pinMode(pins[i], OUTPUT);
            digitalWrite(pins[i], HIGH);
        }
    }
    _lastMessage = (_serial != NULL || _playPausePin >= 0 || _nextPin >= 0 || _previousPin >= 0) ? "JDY-64 control is ready." : "No JDY-64 control path is attached.";
    return _serial != NULL || _playPausePin >= 0 || _nextPin >= 0 || _previousPin >= 0;
}

void NiusAudioJdy64Board::reboot() {
    if (_resetPin >= 0) {
        digitalWrite(_resetPin, LOW);
        delay(20);
        digitalWrite(_resetPin, HIGH);
        _lastMessage = "JDY-64 reboot pulse sent.";
    }
}

bool NiusAudioJdy64Board::sendCommand(const char *command) {
    if (_serial == NULL || command == NULL) {
        _lastMessage = "JDY-64 serial is not ready.";
        return false;
    }
    _serial->print(command);
    _serial->print("\r\n");
    _lastMessage = "JDY-64 command sent.";
    return true;
}

size_t NiusAudioJdy64Board::readResponse(char *buffer, size_t bufferLength, uint32_t timeoutMs) {
    if (_serial == NULL || buffer == NULL || bufferLength == 0) {
        _lastMessage = "JDY-64 serial is not ready.";
        return 0;
    }
    size_t index = 0;
    unsigned long start = millis();
    while ((millis() - start) < timeoutMs && index + 1 < bufferLength) {
        if (_serial->available()) {
            const int value = _serial->read();
            if (value < 0) {
                continue;
            }
            if (value == '\n') {
                break;
            }
            if (value != '\r') {
                buffer[index++] = static_cast<char>(value);
            }
        }
    }
    buffer[index] = '\0';
    _lastMessage = index > 0 ? "JDY-64 response captured." : "JDY-64 response timed out.";
    return index;
}

void NiusAudioJdy64Board::setPowered(bool enabled) {
    if (_powerPin >= 0) {
        digitalWrite(_powerPin, enabled ? HIGH : LOW);
        _lastMessage = enabled ? "JDY-64 power enabled." : "JDY-64 power disabled.";
    }
}

void NiusAudioJdy64Board::setMuted(bool enabled) {
    if (_mutePin >= 0) {
        digitalWrite(_mutePin, enabled ? LOW : HIGH);
        _lastMessage = enabled ? "JDY-64 mute enabled." : "JDY-64 mute disabled.";
    }
}

void NiusAudioJdy64Board::playPause() {
    pulsePin(_playPausePin);
    _lastMessage = "JDY-64 play/pause pulse sent.";
}

void NiusAudioJdy64Board::nextTrack() {
    pulsePin(_nextPin);
    _lastMessage = "JDY-64 next-track pulse sent.";
}

void NiusAudioJdy64Board::previousTrack() {
    pulsePin(_previousPin);
    _lastMessage = "JDY-64 previous-track pulse sent.";
}

const char *NiusAudioJdy64Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioJdy64Board::pulsePin(int pin) {
    if (pin >= 0) {
        digitalWrite(pin, LOW);
        delay(_pulseMs);
        digitalWrite(pin, HIGH);
    }
}
