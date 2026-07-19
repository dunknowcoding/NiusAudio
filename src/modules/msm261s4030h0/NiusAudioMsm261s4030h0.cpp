#include "NiusAudioMsm261s4030h0.h"

NiusAudioMsm261s4030h0Board::NiusAudioMsm261s4030h0Board()
    : NiusAudioDigitalMicBase("MSM261S4030H0") {
    useDefaultPins();
}

void NiusAudioMsm261s4030h0Board::useDefaultPins() {
    setDefaultDigitalMicPins(14, 13, 12);
}
