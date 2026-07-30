#include "NiusAudioEs8311Codec.h"

namespace {

const uint8_t kEs8311DefaultAddress = 0x18;
const uint8_t kRegReset = 0x00;
const uint8_t kRegClockSource = 0x01;
const uint8_t kRegClock02 = 0x02;
const uint8_t kRegClock03 = 0x03;
const uint8_t kRegClock04 = 0x04;
const uint8_t kRegClock05 = 0x05;
const uint8_t kRegClock06 = 0x06;
const uint8_t kRegClock07 = 0x07;
const uint8_t kRegClock08 = 0x08;
const uint8_t kRegSerialInput = 0x09;
const uint8_t kRegSerialOutput = 0x0A;
const uint8_t kRegSystem0D = 0x0D;
const uint8_t kRegSystem0E = 0x0E;
const uint8_t kRegSystem12 = 0x12;
const uint8_t kRegSystem13 = 0x13;
const uint8_t kRegSystem14 = 0x14;
const uint8_t kRegAdcFade = 0x15;
const uint8_t kRegAdcGain = 0x16;
const uint8_t kRegAdcInputGain = 0x17;
const uint8_t kRegAdcDigital = 0x1C;
const uint8_t kRegDacMute = 0x31;
const uint8_t kRegDacVolume = 0x32;
const uint8_t kRegDacControl = 0x37;

const NiusAudioEs8311Codec::ClockProfile kClockProfiles[] = {
    {16000UL, 4096000UL, 1, 0, 1, 1, 0, 0x00, 0xFF, 0x04, 0x10, 0x10},
    {32000UL, 8192000UL, 1, 0, 1, 1, 0, 0x00, 0xFF, 0x04, 0x10, 0x10},
    {44100UL, 11289600UL, 1, 0, 1, 1, 0, 0x00, 0xFF, 0x04, 0x10, 0x10},
    {48000UL, 12288000UL, 1, 0, 1, 1, 0, 0x00, 0xFF, 0x04, 0x10, 0x10},
};

}

NiusAudioEs8311Codec::NiusAudioEs8311Codec()
    : _address(kEs8311DefaultAddress),
      _bitClockAsMasterClock(false),
      _lastMessage("Codec not started.") {}

void NiusAudioEs8311Codec::setAddress(uint8_t address) {
    _address = address;
}

uint8_t NiusAudioEs8311Codec::address() const {
    return _address;
}

void NiusAudioEs8311Codec::useBitClockAsMasterClock(bool enabled) {
    _bitClockAsMasterClock = enabled;
}

bool NiusAudioEs8311Codec::beginControl(TwoWire &wire, const NiusAudioFormat &format) {
    if (!isConnected(wire)) {
        return false;
    }

    if (!writeRegister(wire, kRegReset, 0x1F)) {
        return false;
    }
    delay(20);
    if (!writeRegister(wire, kRegReset, 0x00)) {
        return false;
    }
    if (!writeRegister(wire, kRegReset, 0x80)) {
        return false;
    }
    if (!configureClock(wire, format)) {
        return false;
    }
    if (!configureSerialFormat(wire, format)) {
        return false;
    }
    if (!writeRegister(wire, kRegSystem0D, 0x01)) {
        return false;
    }
    if (!writeRegister(wire, kRegSystem0E, 0x02)) {
        return false;
    }
    if (!writeRegister(wire, kRegSystem12, 0x00)) {
        return false;
    }
    if (!writeRegister(wire, kRegSystem13, 0x10)) {
        return false;
    }
    if (!writeRegister(wire, kRegSystem14, 0x1A)) {
        return false;
    }
    if (!writeRegister(wire, kRegAdcFade, 0x00)) {
        return false;
    }
    if (!writeRegister(wire, kRegAdcGain, 0x00)) {
        return false;
    }
    if (!writeRegister(wire, kRegAdcInputGain, 0xC8)) {
        return false;
    }
    if (!writeRegister(wire, kRegAdcDigital, 0x6A)) {
        return false;
    }
    if (!writeRegister(wire, kRegDacControl, 0x08)) {
        return false;
    }
    if (!setOutputVolume(wire, 70)) {
        return false;
    }
    if (!setMute(wire, false)) {
        return false;
    }

    _lastMessage = "Codec control is ready. Audio transport is not started yet.";
    return true;
}

bool NiusAudioEs8311Codec::isConnected(TwoWire &wire) {
    wire.beginTransmission(_address);
    if (wire.endTransmission() != 0) {
        _lastMessage = "ES8311 did not respond on I2C.";
        return false;
    }
    _lastMessage = "ES8311 responded on I2C.";
    return true;
}

bool NiusAudioEs8311Codec::setOutputVolume(TwoWire &wire, uint8_t percent) {
    if (percent > 100) {
        percent = 100;
    }

    uint8_t regValue = 0;
    if (percent > 0) {
        regValue = (uint16_t(percent) * 256U / 100U) - 1U;
    }

    if (!writeRegister(wire, kRegDacVolume, regValue)) {
        return false;
    }
    _lastMessage = "Output volume updated.";
    return true;
}

bool NiusAudioEs8311Codec::setMute(TwoWire &wire, bool enabled) {
    uint8_t value = 0;
    if (!readRegister(wire, kRegDacMute, value)) {
        return false;
    }

    if (enabled) {
        value |= 0x60;
    } else {
        value &= static_cast<uint8_t>(~0x60);
    }

    if (!writeRegister(wire, kRegDacMute, value)) {
        return false;
    }
    _lastMessage = enabled ? "Output muted." : "Output unmuted.";
    return true;
}

bool NiusAudioEs8311Codec::setMicrophoneGainLevel(TwoWire &wire, uint8_t level) {
    if (level > 8) {
        level = 8;
    }
    if (!writeRegister(wire, kRegAdcGain, level)) {
        return false;
    }
    _lastMessage = "Microphone gain updated.";
    return true;
}

const char *NiusAudioEs8311Codec::lastMessage() const {
    return _lastMessage;
}

bool NiusAudioEs8311Codec::writeRegister(TwoWire &wire, uint8_t reg, uint8_t value) {
    wire.beginTransmission(_address);
    wire.write(reg);
    wire.write(value);
    if (wire.endTransmission() != 0) {
        _lastMessage = "ES8311 register write failed.";
        return false;
    }
    return true;
}

bool NiusAudioEs8311Codec::readRegister(TwoWire &wire, uint8_t reg, uint8_t &value) {
    wire.beginTransmission(_address);
    wire.write(reg);
    if (wire.endTransmission(false) != 0) {
        _lastMessage = "ES8311 register select failed.";
        return false;
    }

    if (wire.requestFrom(static_cast<int>(_address), 1) != 1) {
        _lastMessage = "ES8311 register read failed.";
        return false;
    }

    value = wire.read();
    return true;
}

bool NiusAudioEs8311Codec::configureSerialFormat(TwoWire &wire, const NiusAudioFormat &format) {
    uint8_t inputValue = 0;
    uint8_t outputValue = 0;
    const uint8_t resolutionBits = serialResolutionBits(format.bitsPerSample);

    if (resolutionBits == 0xFF) {
        _lastMessage = "Unsupported sample width for ES8311.";
        return false;
    }

    inputValue |= static_cast<uint8_t>(resolutionBits << 2);
    outputValue |= static_cast<uint8_t>(resolutionBits << 2);

    if (!writeRegister(wire, kRegSerialInput, inputValue)) {
        return false;
    }
    if (!writeRegister(wire, kRegSerialOutput, outputValue)) {
        return false;
    }
    _lastMessage = "ES8311 serial format configured.";
    return true;
}

bool NiusAudioEs8311Codec::configureClock(TwoWire &wire, const NiusAudioFormat &format) {
    const ClockProfile *clock = findClockProfile(format);
    if (clock == NULL) {
        _lastMessage = "Unsupported ES8311 sample rate or MCLK profile.";
        return false;
    }

    uint8_t reg06 = 0;
    // Some compact ES8311 modules do not route a usable external MCLK even
    // when the breakout labels the pad. In BCLK-derived mode bit 7 selects
    // BCLK as the codec clock source; 32-bit stereo slots provide a 64*Fs
    // BCLK, so the x4 pre-multiplier below recreates the 256*Fs clock profile.
    if (!writeRegister(wire, kRegClockSource,
                       _bitClockAsMasterClock ? 0xBF : 0x3F)) {
        return false;
    }
    uint8_t clock02 = static_cast<uint8_t>(
        ((clock->preDiv - 1U) << 5) | (clock->preMulti << 3));
    if (_bitClockAsMasterClock) {
        clock02 |= 0x10;
    }
    if (!writeRegister(wire, kRegClock02, clock02)) {
        return false;
    }
    if (!writeRegister(wire, kRegClock03, static_cast<uint8_t>((clock->fsMode << 6) | clock->adcOsr))) {
        return false;
    }
    if (!writeRegister(wire, kRegClock04, clock->dacOsr)) {
        return false;
    }
    if (!writeRegister(wire, kRegClock05, static_cast<uint8_t>(((clock->adcDiv - 1U) << 4) | (clock->dacDiv - 1U)))) {
        return false;
    }
    if (!readRegister(wire, kRegClock06, reg06)) {
        return false;
    }
    reg06 &= 0xE0;
    if (clock->bclkDiv < 19U) {
        reg06 |= static_cast<uint8_t>((clock->bclkDiv - 1U) << 0);
    } else {
        reg06 |= clock->bclkDiv;
    }
    if (!writeRegister(wire, kRegClock06, reg06)) {
        return false;
    }
    if (!writeRegister(wire, kRegClock07, clock->lrckHigh)) {
        return false;
    }
    if (!writeRegister(wire, kRegClock08, clock->lrckLow)) {
        return false;
    }

    _lastMessage = "ES8311 clock configured.";
    return true;
}

uint8_t NiusAudioEs8311Codec::serialResolutionBits(uint8_t bitsPerSample) const {
    switch (bitsPerSample) {
        case 16:
            return 3;
        case 18:
            return 2;
        case 20:
            return 1;
        case 24:
            return 0;
        case 32:
            return 4;
        default:
            return 0xFF;
    }
}

const NiusAudioEs8311Codec::ClockProfile *NiusAudioEs8311Codec::findClockProfile(const NiusAudioFormat &format) const {
    const uint32_t mclkHz = format.sampleRate * 256UL;
    for (size_t i = 0; i < (sizeof(kClockProfiles) / sizeof(kClockProfiles[0])); ++i) {
        if (kClockProfiles[i].sampleRate == format.sampleRate && kClockProfiles[i].mclkHz == mclkHz) {
            return &kClockProfiles[i];
        }
    }
    return NULL;
}
