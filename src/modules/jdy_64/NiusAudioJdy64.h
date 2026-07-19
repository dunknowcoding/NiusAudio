#ifndef NIUS_AUDIO_JDY64_H
#define NIUS_AUDIO_JDY64_H

#include <Arduino.h>

class NiusAudioJdy64Board {
public:
    NiusAudioJdy64Board();

    // Support scope: broad MCU fit when a board can provide UART or button-style control.

    void useSerial(Stream &serial);
    void setUartControlPins(int resetPin = -1, int powerPin = -1);
    void setButtonPins(int playPausePin = -1, int nextPin = -1, int previousPin = -1, int mutePin = -1);
    void setPulseMs(uint16_t pulseMs);
    bool begin();
    void reboot();
    bool sendCommand(const char *command);
    size_t readResponse(char *buffer, size_t bufferLength, uint32_t timeoutMs = 200);
    void setPowered(bool enabled);
    void setMuted(bool enabled);
    void playPause();
    void nextTrack();
    void previousTrack();
    const char *lastMessage() const;

private:
    void pulsePin(int pin);

    Stream *_serial;
    int _resetPin;
    int _powerPin;
    int _playPausePin;
    int _nextPin;
    int _previousPin;
    int _mutePin;
    uint16_t _pulseMs;
    const char *_lastMessage;
};

#endif
