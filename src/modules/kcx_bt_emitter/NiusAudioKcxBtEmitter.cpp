#include "NiusAudioKcxBtEmitter.h"

NiusAudioKcxBtEmitterBoard::NiusAudioKcxBtEmitterBoard()
    : _serial(NULL), _resetPin(-1), _lastMessage("Not started.") {}

void NiusAudioKcxBtEmitterBoard::useSerial(Stream &serial) {
    _serial = &serial;
}

void NiusAudioKcxBtEmitterBoard::setResetPin(int resetPin) {
    _resetPin = resetPin;
}

bool NiusAudioKcxBtEmitterBoard::begin() {
    if (_resetPin >= 0) {
        pinMode(_resetPin, OUTPUT);
        digitalWrite(_resetPin, HIGH);
    }
    _lastMessage = _serial != NULL ? "KCX BT emitter control is ready." : "Serial stream is not attached.";
    return _serial != NULL;
}

void NiusAudioKcxBtEmitterBoard::reboot() {
    if (_resetPin >= 0) {
        digitalWrite(_resetPin, LOW);
        delay(20);
        digitalWrite(_resetPin, HIGH);
        _lastMessage = "KCX BT emitter reboot pulse sent.";
    }
}

bool NiusAudioKcxBtEmitterBoard::sendCommand(const char *command) {
    if (_serial == NULL || command == NULL) {
        _lastMessage = "KCX BT emitter serial is not ready.";
        return false;
    }
    _serial->print(command);
    _serial->print("\r\n");
    _lastMessage = "KCX BT emitter command sent.";
    return true;
}

size_t NiusAudioKcxBtEmitterBoard::readResponse(char *buffer, size_t bufferLength, uint32_t timeoutMs) {
    if (_serial == NULL || buffer == NULL || bufferLength == 0) {
        _lastMessage = "KCX BT emitter serial is not ready.";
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
    _lastMessage = index > 0 ? "KCX BT emitter response captured." : "KCX BT emitter response timed out.";
    return index;
}

const char *NiusAudioKcxBtEmitterBoard::lastMessage() const {
    return _lastMessage;
}
