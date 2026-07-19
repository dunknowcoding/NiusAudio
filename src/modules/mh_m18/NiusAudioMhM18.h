#ifndef NIUS_AUDIO_MH_M18_H
#define NIUS_AUDIO_MH_M18_H

#include <Arduino.h>

class NiusAudioMhM18Board {
public:
    NiusAudioMhM18Board();

    // Support scope: broad MCU fit for simple button-style control.

    // Set button-control pins exposed by the module or by a companion board.
    void setControlPins(int playPausePin, int nextPin, int previousPin, int volumeUpPin, int volumeDownPin, int powerPin = -1);

    // Set the button pulse width in milliseconds.
    void setPulseMs(uint16_t pulseMs);

    // Prepare all configured control pins.
    bool begin();

    // Optional power control when the module is routed through a switch pin.
    void setPowered(bool enabled);

    // Simulate a play or pause button press.
    void playPause();

    // Simulate a next-track button press.
    void nextTrack();

    // Simulate a previous-track button press.
    void previousTrack();

    // Simulate a volume-up button press.
    void volumeUp();

    // Simulate a volume-down button press.
    void volumeDown();

    const char *lastMessage() const;

private:
    void pulsePin(int pin);

    int _playPausePin;
    int _nextPin;
    int _previousPin;
    int _volumeUpPin;
    int _volumeDownPin;
    int _powerPin;
    uint16_t _pulseMs;
    const char *_lastMessage;
};

#endif
