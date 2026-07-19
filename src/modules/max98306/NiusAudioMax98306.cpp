#include "NiusAudioMax98306.h"

NiusAudioMax98306Board::NiusAudioMax98306Board()
    : _shutdownPin(-1),
      _mutePin(-1),
      _powerPin(-1),
      _enabled(true),
      _muted(false),
      _powered(true),
      _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioMax98306Board::useDefaultPins() {
    _shutdownPin = -1;
    _mutePin = -1;
    _powerPin = -1;
}

void NiusAudioMax98306Board::setControlPins(int shutdownPin, int mutePin, int powerPin) {
    _shutdownPin = shutdownPin;
    _mutePin = mutePin;
    _powerPin = powerPin;
}

bool NiusAudioMax98306Board::begin() {
    if (_powerPin >= 0) {
        pinMode(_powerPin, OUTPUT);
    }
    if (_shutdownPin >= 0) {
        pinMode(_shutdownPin, OUTPUT);
    }
    if (_mutePin >= 0) {
        pinMode(_mutePin, OUTPUT);
    }

    setPowered(_powered);
    setEnabled(_enabled);
    setMuted(_muted);
    _lastMessage = "MAX98306 control pins are ready.";
    return true;
}

void NiusAudioMax98306Board::setEnabled(bool enabled) {
    _enabled = enabled;
    applyPinState(_shutdownPin, enabled);
    _lastMessage = enabled ? "MAX98306 amplifier enabled." : "MAX98306 amplifier disabled.";
}

void NiusAudioMax98306Board::setMuted(bool enabled) {
    _muted = enabled;
    applyPinState(_mutePin, enabled);
    _lastMessage = enabled ? "MAX98306 mute enabled." : "MAX98306 mute disabled.";
}

void NiusAudioMax98306Board::setPowered(bool enabled) {
    _powered = enabled;
    applyPinState(_powerPin, enabled);
    _lastMessage = enabled ? "MAX98306 board power enabled." : "MAX98306 board power disabled.";
}

const char *NiusAudioMax98306Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioMax98306Board::applyPinState(int pin, bool enabled) {
    if (pin >= 0) {
        digitalWrite(pin, enabled ? HIGH : LOW);
    }
}
