#ifndef NIUS_AUDIO_MAX4466_H
#define NIUS_AUDIO_MAX4466_H

#include "../../core/NiusAudioAnalogInputBase.h"

class NiusAudioMax4466Board : public NiusAudioAnalogInputBase {
public:
    NiusAudioMax4466Board();

    // Support scope: broad fit on boards with analog input support.

    // Load a simple analog microphone wiring profile.
    void useDefaultPins();

    // Set the analog output pin and optional module power pin.
    void setPins(int outPin, int powerPin = -1);

    // Prepare the analog input for use.
    bool begin();
};

#endif
