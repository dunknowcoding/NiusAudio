#ifndef NIUS_AUDIO_TPA3116D2_H
#define NIUS_AUDIO_TPA3116D2_H

#include <Arduino.h>

class NiusAudioTpa3116d2Board {
public:
    NiusAudioTpa3116d2Board();

    // Support scope: broad fit when a board already has a valid analog audio source.

    void setControlPins(int mutePin = -1, int standbyPin = -1, int powerPin = -1);
    bool begin();
    void setMuted(bool enabled);
    void setStandby(bool enabled);
    void setPowered(bool enabled);
    const char *lastMessage() const;

private:
    void applyPinState(int pin, bool enabled);

    int _mutePin;
    int _standbyPin;
    int _powerPin;
    bool _muted;
    bool _standby;
    bool _powered;
    const char *_lastMessage;
};

#endif
