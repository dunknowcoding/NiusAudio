#include "NiusAudioMax9814.h"

NiusAudioMax9814Board::NiusAudioMax9814Board()
    : NiusAudioAnalogInputBase("MAX9814"),
      _gainPin(-1),
      _attackReleasePin(-1),
      _enablePin(-1),
      _gainMode(Gain60dB),
      _attackReleaseMode(AttackRelease1To2000) {
    useDefaultPins();
}

void NiusAudioMax9814Board::useDefaultPins() {
    setSamplePin(A0);
    setPowerPin(-1);
}

void NiusAudioMax9814Board::setPins(int outPin, int powerPin) {
    setSamplePin(outPin);
    setPowerPin(powerPin);
}

void NiusAudioMax9814Board::setControlPins(int gainPin, int attackReleasePin, int enablePin) {
    _gainPin = gainPin;
    _attackReleasePin = attackReleasePin;
    _enablePin = enablePin;
}

void NiusAudioMax9814Board::setGainMode(GainMode gainMode) {
    _gainMode = gainMode;
}

void NiusAudioMax9814Board::setAttackReleaseMode(AttackReleaseMode attackReleaseMode) {
    _attackReleaseMode = attackReleaseMode;
}

void NiusAudioMax9814Board::setEnabled(bool enabled) {
    if (_enablePin >= 0) {
        pinMode(_enablePin, OUTPUT);
        digitalWrite(_enablePin, enabled ? HIGH : LOW);
    }
}

bool NiusAudioMax9814Board::begin() {
    applyControlPins();
    return NiusAudioAnalogInputBase::begin();
}

void NiusAudioMax9814Board::applyControlPins() {
    if (_gainPin >= 0) {
        pinMode(_gainPin, OUTPUT);
        if (_gainMode == Gain40dB) {
            digitalWrite(_gainPin, HIGH);
        } else if (_gainMode == Gain50dB) {
            digitalWrite(_gainPin, LOW);
        } else {
            pinMode(_gainPin, INPUT);
        }
    }

    if (_attackReleasePin >= 0) {
        pinMode(_attackReleasePin, OUTPUT);
        if (_attackReleaseMode == AttackRelease1To500) {
            digitalWrite(_attackReleasePin, LOW);
        } else if (_attackReleaseMode == AttackRelease1To4000) {
            digitalWrite(_attackReleasePin, HIGH);
        } else {
            pinMode(_attackReleasePin, INPUT);
        }
    }

    if (_enablePin >= 0) {
        pinMode(_enablePin, OUTPUT);
        digitalWrite(_enablePin, HIGH);
    }
}
