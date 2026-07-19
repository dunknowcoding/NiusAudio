#include "NiusAudioSph0645.h"

NiusAudioSph0645Board::NiusAudioSph0645Board()
    : NiusAudioDigitalMicBase("SPH0645") {
    useDefaultPins();
}

void NiusAudioSph0645Board::useDefaultPins() {
    setDefaultDigitalMicPins(14, 13, 12);
}
