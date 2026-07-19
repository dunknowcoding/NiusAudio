#ifndef NIUS_AUDIO_INMP441_H
#define NIUS_AUDIO_INMP441_H

#include "../../core/NiusAudioDigitalMicBase.h"

class NiusAudioInmp441Board : public NiusAudioDigitalMicBase {
public:
    NiusAudioInmp441Board();

    void useDefaultPins();
};

#endif
