#include "NiusAudioMax4466.h"

NiusAudioMax4466Board::NiusAudioMax4466Board()
    : NiusAudioAnalogInputBase("MAX4466") {
    useDefaultPins();
}

void NiusAudioMax4466Board::useDefaultPins() {
    setSamplePin(A0);
    setPowerPin(-1);
}

void NiusAudioMax4466Board::setPins(int outPin, int powerPin) {
    setSamplePin(outPin);
    setPowerPin(powerPin);
}

bool NiusAudioMax4466Board::begin() {
    return NiusAudioAnalogInputBase::begin();
}
