#include "NiusAudioBk3266.h"

NiusAudioBk3266Board::NiusAudioBk3266Board()
    : _serial(NULL), _resetPin(-1), _lastMessage("Not started.") {}

void NiusAudioBk3266Board::useSerial(Stream &serial) {
    _serial = &serial;
}

void NiusAudioBk3266Board::setResetPin(int resetPin) {
    _resetPin = resetPin;
}

bool NiusAudioBk3266Board::begin() {
    if (_resetPin >= 0) {
        pinMode(_resetPin, OUTPUT);
        digitalWrite(_resetPin, HIGH);
    }
    _lastMessage = _serial != NULL ? "BK3266 control is ready." : "Serial stream is not attached.";
    return _serial != NULL;
}

void NiusAudioBk3266Board::reboot() {
    if (_resetPin >= 0) {
        digitalWrite(_resetPin, LOW);
        delay(20);
        digitalWrite(_resetPin, HIGH);
        _lastMessage = "BK3266 reboot pulse sent.";
    }
}

bool NiusAudioBk3266Board::sendATCommand(const char *command) {
    return sendPrefixedCommand("AT+", command == NULL ? String("") : String(command));
}

bool NiusAudioBk3266Board::sendBTCommand(const char *command) {
    return sendPrefixedCommand("BT+", command == NULL ? String("") : String(command));
}

bool NiusAudioBk3266Board::sendCOMCommand(const char *command) {
    return sendPrefixedCommand("COM+", command == NULL ? String("") : String(command));
}

bool NiusAudioBk3266Board::playPause() {
    return sendCOMCommand("PP");
}

bool NiusAudioBk3266Board::play() {
    return sendCOMCommand("PA");
}

bool NiusAudioBk3266Board::pause() {
    return sendCOMCommand("PU");
}

bool NiusAudioBk3266Board::nextTrack() {
    return sendCOMCommand("PN");
}

bool NiusAudioBk3266Board::previousTrack() {
    return sendCOMCommand("PV");
}

bool NiusAudioBk3266Board::volumeUp() {
    return sendCOMCommand("VP");
}

bool NiusAudioBk3266Board::volumeDown() {
    return sendCOMCommand("VD");
}

bool NiusAudioBk3266Board::setVolume(uint8_t volume) {
    if (volume > 16) {
        volume = 16;
    }
    String command = "V";
    command += volume;
    return sendPrefixedCommand("COM+", command);
}

bool NiusAudioBk3266Board::switchToBluetooth() {
    return sendCOMCommand("MBT");
}

bool NiusAudioBk3266Board::switchToAux() {
    return sendCOMCommand("MAX");
}

bool NiusAudioBk3266Board::queryVolume() {
    return sendCOMCommand("GV");
}

bool NiusAudioBk3266Board::queryName() {
    return sendBTCommand("GNM");
}

bool NiusAudioBk3266Board::queryAddress() {
    return sendBTCommand("GAD");
}

bool NiusAudioBk3266Board::queryPinCode() {
    return sendBTCommand("GPI");
}

bool NiusAudioBk3266Board::queryConnectionStatus() {
    return sendATCommand("MO");
}

bool NiusAudioBk3266Board::queryEqualizer() {
    return sendCOMCommand("MEQ");
}

bool NiusAudioBk3266Board::querySongName() {
    return sendCOMCommand("CT") && sendCOMCommand("GN");
}

bool NiusAudioBk3266Board::querySongTime() {
    return sendCOMCommand("OT") && sendCOMCommand("GN");
}

bool NiusAudioBk3266Board::setEqualizer(EqualizerMode mode) {
    String command = "SETEQ";
    command += equalizerName(mode);
    return sendPrefixedCommand("COM+", command);
}

size_t NiusAudioBk3266Board::readResponse(char *buffer, size_t bufferLength, uint32_t timeoutMs) {
    if (_serial == NULL || buffer == NULL || bufferLength == 0) {
        _lastMessage = "BK3266 serial is not ready.";
        return 0;
    }

    size_t index = 0;
    unsigned long start = millis();
    while ((millis() - start) < timeoutMs && index + 1 < bufferLength) {
        if (_serial->available()) {
            const int value = _serial->read();
            if (value < 0) {
                continue;
            }
            if (value == '\n') {
                break;
            }
            if (value != '\r') {
                buffer[index++] = static_cast<char>(value);
            }
        }
    }
    buffer[index] = '\0';
    _lastMessage = index > 0 ? "BK3266 response captured." : "BK3266 response timed out.";
    return index;
}

const char *NiusAudioBk3266Board::lastMessage() const {
    return _lastMessage;
}

bool NiusAudioBk3266Board::sendPrefixedCommand(const char *prefix, const String &command) {
    if (_serial == NULL || prefix == NULL || command.length() == 0) {
        _lastMessage = "BK3266 serial is not ready or command is empty.";
        return false;
    }
    _serial->print(prefix);
    _serial->print(command);
    _serial->print("\r\n");
    _lastMessage = "BK3266 command sent.";
    return true;
}

const char *NiusAudioBk3266Board::equalizerName(EqualizerMode mode) const {
    switch (mode) {
        case EqualizerBoost:
            return "BOOST";
        case EqualizerTreble:
            return "TREBLE";
        case EqualizerPop:
            return "POP";
        case EqualizerRock:
            return "ROCK";
        case EqualizerClassic:
            return "CLASSIC";
        case EqualizerJazz:
            return "JAZZ";
        case EqualizerDance:
            return "DANCE";
        case EqualizerRap:
            return "R&P";
        case EqualizerNormal:
        default:
            return "NORMAL";
    }
}
