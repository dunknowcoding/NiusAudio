#ifndef NIUS_AUDIO_KCX_BT_EMITTER_H
#define NIUS_AUDIO_KCX_BT_EMITTER_H

#include <Arduino.h>

class NiusAudioKcxBtEmitterBoard {
public:
    NiusAudioKcxBtEmitterBoard();

    // Support scope: best fit on boards that can provide UART control and a clean line-level source.

    // Attach the serial stream used for AT-style control.
    void useSerial(Stream &serial);

    // Optional reset pin for modules that expose it.
    void setResetPin(int resetPin);

    // Prepare the optional reset pin.
    bool begin();

    // Toggle the reset pin when it is exposed.
    void reboot();

    // Send a raw command string followed by CR/LF.
    bool sendCommand(const char *command);

    // Read one response line into the caller buffer.
    size_t readResponse(char *buffer, size_t bufferLength, uint32_t timeoutMs = 200);

    const char *lastMessage() const;

private:
    Stream *_serial;
    int _resetPin;
    const char *_lastMessage;
};

#endif
