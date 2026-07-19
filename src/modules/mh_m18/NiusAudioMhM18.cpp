#include "NiusAudioMhM18.h"

NiusAudioMhM18Board::NiusAudioMhM18Board()
    : _playPausePin(-1),
      _nextPin(-1),
      _previousPin(-1),
      _volumeUpPin(-1),
      _volumeDownPin(-1),
      _powerPin(-1),
      _pulseMs(80),
      _lastMessage("Not started.") {}

void NiusAudioMhM18Board::setControlPins(int playPausePin, int nextPin, int previousPin, int volumeUpPin, int volumeDownPin, int powerPin) {
    _playPausePin = playPausePin;
    _nextPin = nextPin;
    _previousPin = previousPin;
    _volumeUpPin = volumeUpPin;
    _volumeDownPin = volumeDownPin;
    _powerPin = powerPin;
}

void NiusAudioMhM18Board::setPulseMs(uint16_t pulseMs) {
    if (pulseMs > 0) {
        _pulseMs = pulseMs;
    }
}

bool NiusAudioMhM18Board::begin() {
    const int pins[] = {_playPausePin, _nextPin, _previousPin, _volumeUpPin, _volumeDownPin, _powerPin};
    for (size_t i = 0; i < (sizeof(pins) / sizeof(pins[0])); ++i) {
        if (pins[i] >= 0) {
            pinMode(pins[i], OUTPUT);
            digitalWrite(pins[i], HIGH);
        }
    }
    _lastMessage = "MH-M18 control pins are ready.";
    return true;
}

void NiusAudioMhM18Board::setPowered(bool enabled) {
    if (_powerPin >= 0) {
        digitalWrite(_powerPin, enabled ? HIGH : LOW);
        _lastMessage = enabled ? "MH-M18 power enabled." : "MH-M18 power disabled.";
    }
}

void NiusAudioMhM18Board::playPause() {
    pulsePin(_playPausePin);
    _lastMessage = "MH-M18 play/pause pulse sent.";
}

void NiusAudioMhM18Board::nextTrack() {
    pulsePin(_nextPin);
    _lastMessage = "MH-M18 next-track pulse sent.";
}

void NiusAudioMhM18Board::previousTrack() {
    pulsePin(_previousPin);
    _lastMessage = "MH-M18 previous-track pulse sent.";
}

void NiusAudioMhM18Board::volumeUp() {
    pulsePin(_volumeUpPin);
    _lastMessage = "MH-M18 volume-up pulse sent.";
}

void NiusAudioMhM18Board::volumeDown() {
    pulsePin(_volumeDownPin);
    _lastMessage = "MH-M18 volume-down pulse sent.";
}

const char *NiusAudioMhM18Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioMhM18Board::pulsePin(int pin) {
    if (pin >= 0) {
        digitalWrite(pin, LOW);
        delay(_pulseMs);
        digitalWrite(pin, HIGH);
    }
}
