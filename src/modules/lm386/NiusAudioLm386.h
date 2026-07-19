#ifndef NIUS_AUDIO_LM386_H
#define NIUS_AUDIO_LM386_H

#include <Arduino.h>

class NiusAudioLm386Board {
public:
    NiusAudioLm386Board();

    // Support scope: broad analog fit when a board already has a usable analog source.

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
