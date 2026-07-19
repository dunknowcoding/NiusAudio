#ifndef NIUS_AUDIO_ICS43434_H
#define NIUS_AUDIO_ICS43434_H

#include "../../core/NiusAudioDigitalMicBase.h"

class NiusAudioIcs43434Board : public NiusAudioDigitalMicBase {
public:
    NiusAudioIcs43434Board();

    void useDefaultPins();
};

#endif
