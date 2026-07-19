#ifndef NIUS_AUDIO_PAM8403_H
#define NIUS_AUDIO_PAM8403_H

#include <Arduino.h>

class NiusAudioPam8403Board {
public:
    NiusAudioPam8403Board();

    // Support scope: broad fit when a board already has a valid analog audio source.

    void setControlPins(int enablePin = -1, int powerPin = -1);
    bool begin();
    void setEnabled(bool enabled);
    void setPowered(bool enabled);
    const char *lastMessage() const;

private:
    void applyPinState(int pin, bool enabled);

    int _enablePin;
    int _powerPin;
    bool _enabled;
    bool _powered;
    const char *_lastMessage;
};

#endif
