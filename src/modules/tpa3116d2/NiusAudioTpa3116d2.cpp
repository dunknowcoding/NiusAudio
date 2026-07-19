#include "NiusAudioTpa3116d2.h"

NiusAudioTpa3116d2Board::NiusAudioTpa3116d2Board()
    : _mutePin(-1), _standbyPin(-1), _powerPin(-1), _muted(false), _standby(false), _powered(true), _lastMessage("Not started.") {}

void NiusAudioTpa3116d2Board::setControlPins(int mutePin, int standbyPin, int powerPin) {
    _mutePin = mutePin;
    _standbyPin = standbyPin;
    _powerPin = powerPin;
}

bool NiusAudioTpa3116d2Board::begin() {
    if (_mutePin >= 0) {
        pinMode(_mutePin, OUTPUT);
    }
    if (_standbyPin >= 0) {
        pinMode(_standbyPin, OUTPUT);
    }
    if (_powerPin >= 0) {
        pinMode(_powerPin, OUTPUT);
    }
    setPowered(_powered);
    setStandby(_standby);
    setMuted(_muted);
    _lastMessage = "TPA3116D2 control pins are ready.";
    return true;
}

void NiusAudioTpa3116d2Board::setMuted(bool enabled) {
    _muted = enabled;
    applyPinState(_mutePin, enabled);
    _lastMessage = enabled ? "TPA3116D2 mute enabled." : "TPA3116D2 mute disabled.";
}

void NiusAudioTpa3116d2Board::setStandby(bool enabled) {
    _standby = enabled;
    applyPinState(_standbyPin, enabled);
    _lastMessage = enabled ? "TPA3116D2 standby enabled." : "TPA3116D2 standby disabled.";
}

void NiusAudioTpa3116d2Board::setPowered(bool enabled) {
    _powered = enabled;
    applyPinState(_powerPin, enabled);
    _lastMessage = enabled ? "TPA3116D2 power enabled." : "TPA3116D2 power disabled.";
}

const char *NiusAudioTpa3116d2Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioTpa3116d2Board::applyPinState(int pin, bool enabled) {
    if (pin >= 0) {
        digitalWrite(pin, enabled ? HIGH : LOW);
    }
}
