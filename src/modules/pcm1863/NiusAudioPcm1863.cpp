#include "NiusAudioPcm1863.h"

#include "../../core/NiusAudioMath.h"

NiusAudioPcm1863Board::NiusAudioPcm1863Board()
    : _wire(&Wire), _address(0x4A), _inputGainDb(0.0f), _poweredDown(false), _codecControlReady(false), _audioReady(false), _lastMessage("Not started.") {
    useDefaultPins();
}

void NiusAudioPcm1863Board::useDefaultPins() {
    _pins.sdaPin = 8;
    _pins.sclPin = 9;
    _pins.mclkPin = 10;
    _pins.bclkPin = 14;
    _pins.wsPin = 13;
    _pins.doutPin = 12;
    _pins.powerPin = -1;
}

void NiusAudioPcm1863Board::setControlPins(int8_t sdaPin, int8_t sclPin, uint8_t address, int8_t pdnPin) {
    _pins.sdaPin = sdaPin;
    _pins.sclPin = sclPin;
    _address = address;
    _pins.powerPin = pdnPin;
}

void NiusAudioPcm1863Board::setAudioPins(int8_t mclkPin, int8_t bclkPin, int8_t wsPin, int8_t doutPin) {
    _pins.mclkPin = mclkPin;
    _pins.bclkPin = bclkPin;
    _pins.wsPin = wsPin;
    _pins.doutPin = doutPin;
}

void NiusAudioPcm1863Board::setFormat(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channelCount) {
    _format.sampleRate = sampleRate;
    _format.bitsPerSample = bitsPerSample;
    _format.channelCount = channelCount;
}

void NiusAudioPcm1863Board::useWire(TwoWire &wire) {
    _wire = &wire;
}

void NiusAudioPcm1863Board::setInputGainDb(float inputGainDb) {
    _inputGainDb = inputGainDb;
}

float NiusAudioPcm1863Board::inputGainDb() const {
    return _inputGainDb;
}

void NiusAudioPcm1863Board::setPoweredDown(bool enabled) {
    _poweredDown = enabled;
    applyPowerState();
}

bool NiusAudioPcm1863Board::begin() {
    applyPowerState();
    beginWire();
    _codecControlReady = probeCodec();
    if (_codecControlReady) {
        _lastMessage = "PCM1863 control shell is ready.";
    }
    return _codecControlReady;
}

bool NiusAudioPcm1863Board::beginAudio() {
    if (!_codecControlReady && !begin()) {
        return false;
    }
    _audioReady = NiusAudioBackend::beginAudio(_pins, _format);
    _lastMessage = _audioReady ? "PCM1863 audio transport is ready." : NiusAudioBackend::backendStatus();
    return _audioReady;
}

void NiusAudioPcm1863Board::endAudio() {
    NiusAudioBackend::endAudio();
    _audioReady = false;
    _lastMessage = "PCM1863 audio transport stopped.";
}

bool NiusAudioPcm1863Board::codecControlReady() const {
    return _codecControlReady;
}

bool NiusAudioPcm1863Board::audioReady() const {
    return _audioReady;
}

size_t NiusAudioPcm1863Board::readSamples(int16_t *samples, size_t sampleCount) {
    return _audioReady ? NiusAudioBackend::readMonoSamples(samples, sampleCount) : 0;
}

uint16_t NiusAudioPcm1863Board::captureAverageLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        return 0;
    }
    int16_t buffer[64];
    uint32_t total = 0;
    size_t processed = 0;
    while (processed < sampleCount) {
        size_t chunk = sampleCount - processed;
        if (chunk > (sizeof(buffer) / sizeof(buffer[0]))) {
            chunk = sizeof(buffer) / sizeof(buffer[0]);
        }
        const size_t actual = readSamples(buffer, chunk);
        if (actual == 0) {
            break;
        }
        for (size_t i = 0; i < actual; ++i) {
            total += niusAudioPcmMagnitude(buffer[i]);
        }
        processed += actual;
        if (actual != chunk) {
            break;
        }
    }
    return processed == 0 ? 0 : static_cast<uint16_t>(total / processed);
}

uint16_t NiusAudioPcm1863Board::capturePeakLevel(size_t sampleCount) {
    if (!_audioReady || sampleCount == 0) {
        return 0;
    }
    int16_t buffer[64];
    uint16_t peak = 0;
    size_t processed = 0;
    while (processed < sampleCount) {
        size_t chunk = sampleCount - processed;
        if (chunk > (sizeof(buffer) / sizeof(buffer[0]))) {
            chunk = sizeof(buffer) / sizeof(buffer[0]);
        }
        const size_t actual = readSamples(buffer, chunk);
        if (actual == 0) {
            break;
        }
        for (size_t i = 0; i < actual; ++i) {
            const uint16_t level = niusAudioPcmMagnitude(buffer[i]);
            if (level > peak) {
                peak = level;
            }
        }
        processed += actual;
        if (actual != chunk) {
            break;
        }
    }
    return peak;
}

const NiusAudioPins &NiusAudioPcm1863Board::pins() const {
    return _pins;
}

const NiusAudioFormat &NiusAudioPcm1863Board::format() const {
    return _format;
}

const char *NiusAudioPcm1863Board::lastMessage() const {
    return _lastMessage;
}

void NiusAudioPcm1863Board::beginWire() {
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

bool NiusAudioPcm1863Board::probeCodec() {
    _wire->beginTransmission(_address);
    if (_wire->endTransmission() != 0) {
        _lastMessage = "PCM1863 did not respond on I2C.";
        return false;
    }
    _lastMessage = "PCM1863 responded on I2C.";
    return true;
}

void NiusAudioPcm1863Board::applyPowerState() {
    if (_pins.powerPin >= 0) {
        pinMode(_pins.powerPin, OUTPUT);
        digitalWrite(_pins.powerPin, _poweredDown ? LOW : HIGH);
    }
}
