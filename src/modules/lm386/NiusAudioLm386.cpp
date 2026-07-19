#include "NiusAudioLm386.h"

NiusAudioLm386Board::NiusAudioLm386Board()
    : _enablePin(-1), _powerPin(-1), _enabled(true), _powered(true), _lastMessage("Not started.") {}

void NiusAudioLm386Board::setControlPins(int enablePin, int powerPin) {
    _enablePin = enablePin;
    _powerPin = powerPin;
}

bool NiusAudioLm386Board::begin() {
    if (_enablePin >= 0) {
        pinMode(_enablePin, OUTPUT);
    }
    if (_powerPin >= 0) {
        pinMode(_powerPin, OUTPUT);
    }
    setPowered(_powered);
    setEnabled(_enabled);
    _lastMessage = "LM386 control pins are ready.";
    return true;
}

void NiusAudioLm386Board::setEnabled(bool enabled) {
    _enabled = enabled;
    applyPinState(_enablePin, enabled);
    _lastMessage = enabled ? "LM386 enabled." : "LM386 disabled.";
}

void NiusAudioLm386Board::setPowered(bool enabled) {
    _powered = enabled;
    applyPinState(_powerPin, enabled);
    _lastMessage = enabled ? "LM386 power enabled." : "LM386 power disabled.";
}

const char *NiusAudioLm386Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioLm386Board::applyPinState(int pin, bool enabled) {
    if (pin >= 0) {
        digitalWrite(pin, enabled ? HIGH : LOW);
    }
}
