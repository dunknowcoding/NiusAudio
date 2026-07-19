#include "NiusAudioPam8403.h"

NiusAudioPam8403Board::NiusAudioPam8403Board()
    : _enablePin(-1), _powerPin(-1), _enabled(true), _powered(true), _lastMessage("Not started.") {}

void NiusAudioPam8403Board::setControlPins(int enablePin, int powerPin) {
    _enablePin = enablePin;
    _powerPin = powerPin;
}

bool NiusAudioPam8403Board::begin() {
    if (_enablePin >= 0) {
        pinMode(_enablePin, OUTPUT);
    }
    if (_powerPin >= 0) {
        pinMode(_powerPin, OUTPUT);
    }
    setPowered(_powered);
    setEnabled(_enabled);
    _lastMessage = "PAM8403 control pins are ready.";
    return true;
}

void NiusAudioPam8403Board::setEnabled(bool enabled) {
    _enabled = enabled;
    applyPinState(_enablePin, enabled);
    _lastMessage = enabled ? "PAM8403 enabled." : "PAM8403 disabled.";
}

void NiusAudioPam8403Board::setPowered(bool enabled) {
    _powered = enabled;
    applyPinState(_powerPin, enabled);
    _lastMessage = enabled ? "PAM8403 power enabled." : "PAM8403 power disabled.";
}

const char *NiusAudioPam8403Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioPam8403Board::applyPinState(int pin, bool enabled) {
    if (pin >= 0) {
        digitalWrite(pin, enabled ? HIGH : LOW);
    }
}
