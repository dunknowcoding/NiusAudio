#include "NiusAudioInmp441.h"

NiusAudioInmp441Board::NiusAudioInmp441Board()
    : NiusAudioDigitalMicBase("INMP441") {
    useDefaultPins();
}

void NiusAudioInmp441Board::useDefaultPins() {
    setDefaultDigitalMicPins(14, 13, 12);
}
