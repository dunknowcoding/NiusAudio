#include "NiusAudioIcs43434.h"

NiusAudioIcs43434Board::NiusAudioIcs43434Board()
    : NiusAudioDigitalMicBase("ICS43434") {
    useDefaultPins();
}

void NiusAudioIcs43434Board::useDefaultPins() {
    setDefaultDigitalMicPins(14, 13, 12);
}
