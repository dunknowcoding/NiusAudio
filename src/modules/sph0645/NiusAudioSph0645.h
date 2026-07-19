#ifndef NIUS_AUDIO_SPH0645_H
#define NIUS_AUDIO_SPH0645_H

#include "../../core/NiusAudioDigitalMicBase.h"

class NiusAudioSph0645Board : public NiusAudioDigitalMicBase {
public:
    NiusAudioSph0645Board();

    void useDefaultPins();
};

#endif
