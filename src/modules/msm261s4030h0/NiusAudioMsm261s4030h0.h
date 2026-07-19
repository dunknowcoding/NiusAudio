#ifndef NIUS_AUDIO_MSM261S4030H0_H
#define NIUS_AUDIO_MSM261S4030H0_H

#include "../../core/NiusAudioDigitalMicBase.h"

class NiusAudioMsm261s4030h0Board : public NiusAudioDigitalMicBase {
public:
    NiusAudioMsm261s4030h0Board();

    void useDefaultPins();
};

#endif
