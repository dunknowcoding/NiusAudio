#ifndef NIUS_AUDIO_MAX98306_H
#define NIUS_AUDIO_MAX98306_H

#include <Arduino.h>

class NiusAudioMax98306Board {
public:
    NiusAudioMax98306Board();

    // Support scope: broad fit when a board already has a valid analog audio source.

    // Load a neutral wiring profile with no optional control pins assigned.
    void useDefaultPins();

    // Set optional shutdown, mute, and board-power control pins.
    void setControlPins(int shutdownPin = -1, int mutePin = -1, int powerPin = -1);

    // Prepare configured control pins and apply the current states.
    bool begin();

    // Enable or disable the amplifier through the shutdown pin when exposed.
    void setEnabled(bool enabled);

    // Enable or disable mute through the mute pin when exposed.
    void setMuted(bool enabled);

    // Enable or disable an optional board-level power pin.
    void setPowered(bool enabled);

    // Returns the last short status string.
    const char *lastMessage() const;

private:
    void applyPinState(int pin, bool enabled);

    int _shutdownPin;
    int _mutePin;
    int _powerPin;
    bool _enabled;
    bool _muted;
    bool _powered;
    const char *_lastMessage;
};

#endif
