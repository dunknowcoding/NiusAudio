#include "NiusAudioWm8960.h"

namespace {
const uint8_t kWm8960LeftInVol = 0x00;
const uint8_t kWm8960RightInVol = 0x01;
const uint8_t kWm8960Lout1Vol = 0x02;
const uint8_t kWm8960Rout1Vol = 0x03;
const uint8_t kWm8960Clk1 = 0x04;
const uint8_t kWm8960Ctr1 = 0x05;
const uint8_t kWm8960Ctr2 = 0x06;
const uint8_t kWm8960AudioIntf0 = 0x07;
const uint8_t kWm8960AudioIntf1 = 0x09;
const uint8_t kWm8960LeftDacVol = 0x0A;
const uint8_t kWm8960RightDacVol = 0x0B;
const uint8_t kWm8960LeftAdcVol = 0x15;
const uint8_t kWm8960RightAdcVol = 0x16;
const uint8_t kWm8960PwrMgmt1 = 0x19;
const uint8_t kWm8960PwrMgmt2 = 0x1A;
const uint8_t kWm8960AdclSigPath = 0x20;
const uint8_t kWm8960AdcrSigPath = 0x21;
const uint8_t kWm8960LeftOutMix = 0x22;
const uint8_t kWm8960RightOutMix = 0x25;
const uint8_t kWm8960Lout2Vol = 0x28;
const uint8_t kWm8960Rout2Vol = 0x29;
const uint8_t kWm8960PwrMgmt3 = 0x2F;
const uint8_t kWm8960ClassDCtrl1 = 0x31;
const uint8_t kWm8960ResetReg = 0x0F;

const uint16_t kWm8960InputUpdate = 0x100;
const uint16_t kWm8960InputMute = 0x080;
const uint16_t kWm8960InputVol0dB = 0x017;
const uint16_t kWm8960InputVol30dB = 0x03F;
const uint16_t kWm8960OutputUpdate = 0x100;
const uint16_t kWm8960OutputVol0dB = 0x079;
const uint16_t kWm8960OutputVol6dB = 0x07F;
const uint16_t kWm8960DacVol0dB = 0x0FF;
const uint16_t kWm8960AdcVol0dB = 0x0C3;
const uint16_t kWm8960Vmid50k = 0x080;
const uint16_t kWm8960VrefUp = 0x040;
const uint16_t kWm8960AinlUp = 0x020;
const uint16_t kWm8960AinrUp = 0x010;
const uint16_t kWm8960AdclUp = 0x008;
const uint16_t kWm8960AdcrUp = 0x004;
const uint16_t kWm8960MicbiasUp = 0x002;
const uint16_t kWm8960DaclUp = 0x100;
const uint16_t kWm8960DacrUp = 0x080;
const uint16_t kWm8960Lout1Up = 0x040;
const uint16_t kWm8960Rout1Up = 0x020;
const uint16_t kWm8960SpklUp = 0x010;
const uint16_t kWm8960SpkrUp = 0x008;
const uint16_t kWm8960PllUp = 0x001;
const uint16_t kWm8960LmicUp = 0x020;
const uint16_t kWm8960RmicUp = 0x010;
const uint16_t kWm8960LomixUp = 0x008;
const uint16_t kWm8960RomixUp = 0x004;
const uint16_t kWm8960Mn1Con = 0x100;
const uint16_t kWm8960Mp2Con = 0x040;
const uint16_t kWm8960Mp3Con = 0x080;
const uint16_t kWm8960Mic2bCon = 0x008;
const uint16_t kWm8960Ld2lo = 0x100;
const uint16_t kWm8960Rd2ro = 0x100;
const uint16_t kWm8960DacMute = 0x008;
const uint16_t kWm8960DacSoftRamp = 0x008;
const uint16_t kWm8960ClassDEnable = 0x0F7;
const uint16_t kWm8960ClockMclk = 0x000;
const uint16_t kWm8960SysclkDiv1 = 0x000;
const uint16_t kWm8960DacDiv1 = 0x000;
const uint16_t kWm8960DacDiv3 = 0x018;
const uint16_t kWm8960AdcDiv1 = 0x000;
const uint16_t kWm8960AdcDiv3 = 0x0C0;
const uint16_t kWm8960FormatI2s = 0x002;
const uint16_t kWm8960WordLen16 = 0x000;
const uint16_t kWm8960WordLen24 = 0x008;
const uint16_t kWm8960SlaveMode = 0x000;
const uint16_t kWm8960LoopbackEnable = 0x001;
}

NiusAudioWm8960Board::NiusAudioWm8960Board()
    : _wire(&Wire), _address(0x1A), _inputPath(InputMic1), _headphoneEnabled(true), _speakerEnabled(false), _codecControlReady(false), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
    memset(_registerMap, 0, sizeof(_registerMap));
}

void NiusAudioWm8960Board::useDefaultPins() {
    _pins.sdaPin = 8;
    _pins.sclPin = 9;
    _pins.mclkPin = 10;
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.doutPin = 12;
    _pins.dinPin = 11;
}

void NiusAudioWm8960Board::setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address) {
    _pins.sdaPin = sdaPin;
    _pins.sclPin = sclPin;
    _address = address;
}

void NiusAudioWm8960Board::setAudioPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin, int8_t dinPin) {
    _pins.mclkPin = mclkPin;
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.doutPin = doutPin;
    _pins.dinPin = dinPin;
}

void NiusAudioWm8960Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioWm8960Board::useWire(TwoWire &wire) {
    _wire = &wire;
}

void NiusAudioWm8960Board::useInputPath(InputPath inputPath) {
    _inputPath = inputPath;
}

void NiusAudioWm8960Board::setHeadphoneEnabled(bool enabled) {
    _headphoneEnabled = enabled;
}

void NiusAudioWm8960Board::setSpeakerEnabled(bool enabled) {
    _speakerEnabled = enabled;
}

bool NiusAudioWm8960Board::setOutputVolume(uint8_t volume) {
    if (!_codecControlReady || volume > kWm8960OutputVol6dB) {
        return false;
    }
    return writeRegister(kWm8960Lout1Vol, kWm8960OutputUpdate | volume)
        && writeRegister(kWm8960Rout1Vol, kWm8960OutputUpdate | volume)
        && (!_speakerEnabled || (writeRegister(kWm8960Lout2Vol, kWm8960OutputUpdate | volume) && writeRegister(kWm8960Rout2Vol, kWm8960OutputUpdate | volume)));
}

bool NiusAudioWm8960Board::setInputVolume(uint8_t volume) {
    if (!_codecControlReady || volume > kWm8960InputVol30dB) {
        return false;
    }
    return writeRegister(kWm8960LeftInVol, kWm8960InputUpdate | volume)
        && writeRegister(kWm8960RightInVol, kWm8960InputUpdate | volume);
}

bool NiusAudioWm8960Board::setMuted(bool enabled) {
    if (!_codecControlReady) {
        return false;
    }
    return updateRegister(kWm8960Ctr1, enabled ? kWm8960DacMute : 0x000, kWm8960DacMute);
}

bool NiusAudioWm8960Board::setLoopbackEnabled(bool enabled) {
    if (!_codecControlReady) {
        return false;
    }
    return updateRegister(kWm8960AudioIntf1, enabled ? kWm8960LoopbackEnable : 0x000, kWm8960LoopbackEnable);
}

bool NiusAudioWm8960Board::begin() {
    beginWire();
    _codecControlReady = probeCodec();
    if (!_codecControlReady) {
        return false;
    }
    if (!writeRegister(kWm8960ResetReg, 0x0000)) {
        _lastMessage = "WM8960 reset write failed.";
        _codecControlReady = false;
        return false;
    }
    if (!applyDefaultControl()) {
        _codecControlReady = false;
        return false;
    }
    _lastMessage = "WM8960 control is ready.";
    return true;
}

bool NiusAudioWm8960Board::beginAudio() {
    if (!_codecControlReady && !begin()) {
        return false;
    }
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "WM8960 audio transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioWm8960Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "WM8960 audio transport stopped.";
}

bool NiusAudioWm8960Board::codecControlReady() const {
    return _codecControlReady;
}

bool NiusAudioWm8960Board::audioReady() const {
    return _audioReady;
}

size_t NiusAudioWm8960Board::writeSamples(const int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::writeMonoSamples(samples, sampleCount) : 0;
}

size_t NiusAudioWm8960Board::readSamples(int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::readMonoSamples(samples, sampleCount) : 0;
}

const NiusAudioPins &NiusAudioWm8960Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioWm8960Board::format() const {
    return _format;
}

const char *NiusAudioWm8960Board::lastMessage() const {
    return _lastMessage;
}

bool NiusAudioWm8960Board::probeCodec() {
    _wire->beginTransmission(_address);
    if (_wire->endTransmission() != 0) {
        _lastMessage = "WM8960 did not respond on I2C.";
        return false;
    }
    _lastMessage = "WM8960 responded on I2C.";
    return true;
}

bool NiusAudioWm8960Board::writeRegister(uint8_t reg, uint16_t value) {
    const uint8_t firstByte = static_cast<uint8_t>((reg << 1) | ((value >> 8) & 0x01));
    const uint8_t secondByte = static_cast<uint8_t>(value & 0xFF);
    _wire->beginTransmission(_address);
    _wire->write(firstByte);
    _wire->write(secondByte);
    const bool success = _wire->endTransmission() == 0;
    if (success && reg < (sizeof(_registerMap) / sizeof(_registerMap[0]))) {
        _registerMap[reg] = value;
    }
    return success;
}

bool NiusAudioWm8960Board::updateRegister(uint8_t reg, uint16_t value, uint16_t mask) {
    uint16_t current = 0;
    if (reg < (sizeof(_registerMap) / sizeof(_registerMap[0]))) {
        current = _registerMap[reg];
    }
    current &= static_cast<uint16_t>(~mask);
    current |= (value & mask);
    return writeRegister(reg, current);
}

bool NiusAudioWm8960Board::applyDefaultControl() {
    if (!configureClocking()) {
        _lastMessage = "WM8960 clock configuration failed.";
        return false;
    }

    uint16_t pwr1 = kWm8960VrefUp | kWm8960Vmid50k | kWm8960AinlUp | kWm8960AinrUp | kWm8960AdclUp | kWm8960AdcrUp | kWm8960MicbiasUp;
    uint16_t pwr2 = kWm8960DaclUp | kWm8960DacrUp;
    uint16_t pwr3 = kWm8960LmicUp | kWm8960RmicUp;

    if (_headphoneEnabled) {
        pwr2 |= kWm8960Lout1Up | kWm8960Rout1Up;
        pwr3 |= kWm8960LomixUp | kWm8960RomixUp;
    }
    if (_speakerEnabled) {
        pwr2 |= kWm8960SpklUp | kWm8960SpkrUp;
        pwr3 |= kWm8960LomixUp | kWm8960RomixUp;
    }

    uint16_t inputPath = kWm8960Mic2bCon;
    if (_inputPath == InputMic1) {
        inputPath |= kWm8960Mn1Con;
    } else if (_inputPath == InputMic2) {
        inputPath |= kWm8960Mp2Con;
    } else {
        inputPath |= kWm8960Mp3Con;
    }

    return writeRegister(kWm8960PwrMgmt1, pwr1)
        && writeRegister(kWm8960PwrMgmt2, pwr2)
        && writeRegister(kWm8960PwrMgmt3, pwr3)
        && writeRegister(kWm8960AdclSigPath, inputPath)
        && writeRegister(kWm8960AdcrSigPath, inputPath)
        && writeRegister(kWm8960LeftInVol, kWm8960InputUpdate | kWm8960InputVol0dB)
        && writeRegister(kWm8960RightInVol, kWm8960InputUpdate | kWm8960InputVol0dB)
        && writeRegister(kWm8960LeftAdcVol, kWm8960OutputUpdate | kWm8960AdcVol0dB)
        && writeRegister(kWm8960RightAdcVol, kWm8960OutputUpdate | kWm8960AdcVol0dB)
        && writeRegister(kWm8960LeftDacVol, kWm8960OutputUpdate | kWm8960DacVol0dB)
        && writeRegister(kWm8960RightDacVol, kWm8960OutputUpdate | kWm8960DacVol0dB)
        && writeRegister(kWm8960LeftOutMix, kWm8960Ld2lo)
        && writeRegister(kWm8960RightOutMix, kWm8960Rd2ro)
        && (!_headphoneEnabled || (writeRegister(kWm8960Lout1Vol, kWm8960OutputUpdate | kWm8960OutputVol0dB) && writeRegister(kWm8960Rout1Vol, kWm8960OutputUpdate | kWm8960OutputVol0dB)))
        && (!_speakerEnabled || (writeRegister(kWm8960ClassDCtrl1, kWm8960ClassDEnable) && writeRegister(kWm8960Lout2Vol, kWm8960OutputUpdate | kWm8960OutputVol0dB) && writeRegister(kWm8960Rout2Vol, kWm8960OutputUpdate | kWm8960OutputVol0dB)))
        && writeRegister(kWm8960Ctr2, kWm8960DacSoftRamp)
        && writeRegister(kWm8960Ctr1, 0x000);
}

bool NiusAudioWm8960Board::configureClocking() {
    return writeRegister(kWm8960Clk1, sampleRateClockBits() | kWm8960ClockMclk | kWm8960SysclkDiv1)
        && writeRegister(kWm8960AudioIntf0, kWm8960SlaveMode | wordLengthBits() | kWm8960FormatI2s);
}

uint16_t NiusAudioWm8960Board::wordLengthBits() const {
    switch (_format.bitsPerSample) {
        case 24:
            return kWm8960WordLen24;
        case 16:
        default:
            return kWm8960WordLen16;
    }
}

uint16_t NiusAudioWm8960Board::sampleRateClockBits() const {
    switch (_format.sampleRate) {
        case 16000:
            return kWm8960DacDiv3 | kWm8960AdcDiv3;
        case 44100:
        case 48000:
        default:
            return kWm8960DacDiv1 | kWm8960AdcDiv1;
    }
}

void NiusAudioWm8960Board::beginWire() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    _wire->begin(_pins.sdaPin, _pins.sclPin, 400000U);
#elif defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_MBED_RP2040) || defined(ARDUINO_ARCH_RP2350) || defined(ARDUINO_ARCH_MBED_RP2350)
    _wire->setSDA(_pins.sdaPin);
    _wire->setSCL(_pins.sclPin);
    _wire->setClock(400000U);
    _wire->begin();
#else
    _wire->begin();
#endif
}
