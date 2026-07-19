#ifndef NIUS_AUDIO_BK3266_H
#define NIUS_AUDIO_BK3266_H

#include <Arduino.h>

class NiusAudioBk3266Board {
public:
    enum EqualizerMode {
        EqualizerNormal,
        EqualizerBoost,
        EqualizerTreble,
        EqualizerPop,
        EqualizerRock,
        EqualizerClassic,
        EqualizerJazz,
        EqualizerDance,
        EqualizerRap,
    };

    NiusAudioBk3266Board();

    // Support scope: broad MCU fit when a board can provide UART control.

    // Attach the serial stream used for command transport.
    void useSerial(Stream &serial);

    // Optional reset pin for modules that expose it.
    void setResetPin(int resetPin);

    // Prepare the optional reset pin.
    bool begin();

    // Toggle the hardware reset pin when it is exposed.
    void reboot();

    // Send one raw command with the requested prefix.
    bool sendATCommand(const char *command);
    bool sendBTCommand(const char *command);
    bool sendCOMCommand(const char *command);

    // Common playback and routing helpers.
    bool playPause();
    bool play();
    bool pause();
    bool nextTrack();
    bool previousTrack();
    bool volumeUp();
    bool volumeDown();
    bool setVolume(uint8_t volume);
    bool switchToBluetooth();
    bool switchToAux();

    // Common query helpers.
    bool queryVolume();
    bool queryName();
    bool queryAddress();
    bool queryPinCode();
    bool queryConnectionStatus();
    bool queryEqualizer();
    bool querySongName();
    bool querySongTime();

    // BK3266-specific equalizer control.
    bool setEqualizer(EqualizerMode mode);

    // Read one response line into the caller buffer.
    size_t readResponse(char *buffer, size_t bufferLength, uint32_t timeoutMs = 200);

    const char *lastMessage() const;

private:
    bool sendPrefixedCommand(const char *prefix, const String &command);
    const char *equalizerName(EqualizerMode mode) const;

    Stream *_serial;
    int _resetPin;
    const char *_lastMessage;
};

#endif
