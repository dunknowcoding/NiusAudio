#ifndef NIUS_AUDIO_MAX9814_H
#define NIUS_AUDIO_MAX9814_H

#include "../../core/NiusAudioAnalogInputBase.h"

class NiusAudioMax9814Board : public NiusAudioAnalogInputBase {
public:
    enum GainMode {
        Gain40dB,
        Gain50dB,
        Gain60dB,
    };

    enum AttackReleaseMode {
        AttackRelease1To500,
        AttackRelease1To2000,
        AttackRelease1To4000,
    };

    NiusAudioMax9814Board();

    // Support scope: broad fit on boards with analog input support.

    // Load a simple analog microphone wiring profile.
    void useDefaultPins();

    // Set the analog output pin and optional module power pin.
    void setPins(int outPin, int powerPin = -1);

    // Set optional control pins for gain, attack-release, and shutdown.
    void setControlPins(int gainPin = -1, int attackReleasePin = -1, int enablePin = -1);

    // Select the module gain strap.
    void setGainMode(GainMode gainMode);

    // Select the module attack-release strap.
    void setAttackReleaseMode(AttackReleaseMode attackReleaseMode);

    // Enable or disable the module when a shutdown pin is exposed.
    void setEnabled(bool enabled);

    // Apply the control pins and prepare analog sampling.
    bool begin();

private:
    void applyControlPins();

    int _gainPin;
    int _attackReleasePin;
    int _enablePin;
    GainMode _gainMode;
    AttackReleaseMode _attackReleaseMode;
};

#endif
