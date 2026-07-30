#include "../../core/NiusAudioBackend.h"

#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
#include <ESP_I2S.h>
#endif

namespace {

#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)

I2SClass gI2s;
bool gAudioActive = false;
bool gWide16BitSlots = false;
int8_t gCaptureSlot = -1;
const char *gBackendStatus = "ESP32 I2S transport is available.";

i2s_data_bit_width_t toEsp32BitWidth(uint8_t bitsPerSample) {
    switch (bitsPerSample) {
        case 8:
            return I2S_DATA_BIT_WIDTH_8BIT;
        case 16:
            return I2S_DATA_BIT_WIDTH_16BIT;
        case 24:
            return I2S_DATA_BIT_WIDTH_24BIT;
        case 32:
            return I2S_DATA_BIT_WIDTH_32BIT;
        default:
            return I2S_DATA_BIT_WIDTH_16BIT;
    }
}

#endif

const char *detectPlatformName() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    return "ESP32";
#elif defined(ARDUINO_ARCH_RP2350) || defined(ARDUINO_ARCH_MBED_RP2350)
    return "RP2350";
#elif defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_MBED_RP2040)
    return "RP2040";
#elif defined(ARDUINO_ARCH_NRF52)
    return "nRF52";
#elif defined(ARDUINO_ARCH_STM32) || defined(ARDUINO_ARCH_STM32F1) || defined(ARDUINO_ARCH_STM32F4)
    return "STM32";
#elif defined(ARDUINO_ARCH_AVR)
    return "AVR";
#elif defined(ARDUINO_ARCH_SAMD)
    return "SAMD";
#elif defined(ARDUINO_ARCH_RENESAS)
    return "Renesas";
#else
    return "Generic Arduino";
#endif
}

const char *detectBackendStatus() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    return gBackendStatus;
#elif defined(ARDUINO_ARCH_RP2350) || defined(ARDUINO_ARCH_MBED_RP2350)
    return "Platform detected. Codec control can compile. RP2350 transport backend is not implemented yet.";
#elif defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_MBED_RP2040)
    return "Platform detected. Codec control is ready. Audio transport backend is not implemented yet.";
#elif defined(ARDUINO_ARCH_NRF52)
    return "Platform detected. Codec control is ready. Audio transport backend is not implemented yet.";
#elif defined(ARDUINO_ARCH_STM32) || defined(ARDUINO_ARCH_STM32F1) || defined(ARDUINO_ARCH_STM32F4)
    return "Platform detected. Codec control is ready. Audio transport backend is not implemented yet.";
#elif defined(ARDUINO_ARCH_AVR)
    return "Platform detected. Codec control can compile. Audio streaming features stay gated off.";
#elif defined(ARDUINO_ARCH_SAMD)
    return "Platform detected. Codec control can compile. SAMD transport backend is not implemented yet.";
#elif defined(ARDUINO_ARCH_RENESAS)
    return "Platform detected. Codec control can compile. Renesas transport backend is not implemented yet.";
#else
    return "Platform detected. Codec control can compile. Audio streaming backend is not implemented yet.";
#endif
}

}  // namespace

const char *NiusAudioBackend::platformName() {
    return detectPlatformName();
}

const char *NiusAudioBackend::backendStatus() {
    return detectBackendStatus();
}

bool NiusAudioBackend::supportsPlayback() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    return true;
#else
    return false;
#endif
}

bool NiusAudioBackend::supportsRecording() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    return true;
#else
    return false;
#endif
}

bool NiusAudioBackend::supportsCodecControl() {
    return true;
}

bool NiusAudioBackend::beginAudio(const NiusAudioPins &pins,
                                  const NiusAudioFormat &format,
                                  bool wide16BitSlots) {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    endAudio();

    if (format.sampleRate < 8000UL || format.sampleRate > 192000UL) {
        gBackendStatus = "ESP32 I2S rejected the sample rate.";
        return false;
    }
    if (format.bitsPerSample != 16U) {
        gBackendStatus = "ESP32 I2S int16 API requires 16-bit samples.";
        return false;
    }
    if ((format.channelCount != 1U && format.channelCount != 2U) ||
        pins.bclkPin < 0 || pins.wsPin < 0 ||
        (pins.dinPin < 0 && pins.doutPin < 0)) {
        gBackendStatus = "ESP32 I2S rejected the channel count or pin map.";
        return false;
    }
    gI2s.setPins(pins.bclkPin, pins.wsPin, pins.dinPin, pins.doutPin, pins.mclkPin);
    gWide16BitSlots = wide16BitSlots && format.bitsPerSample == 16U;
    if (!gI2s.begin(I2S_MODE_STD, format.sampleRate,
                    gWide16BitSlots ? I2S_DATA_BIT_WIDTH_32BIT
                                    : toEsp32BitWidth(format.bitsPerSample),
                    I2S_SLOT_MODE_STEREO)) {
        gAudioActive = false;
        gWide16BitSlots = false;
        gBackendStatus = "ESP32 I2S peripheral start failed.";
        return false;
    }

    gAudioActive = true;
    gCaptureSlot = -1;
    gBackendStatus = "ESP32 I2S transport is active.";
    return true;
#else
    (void)pins;
    (void)format;
    (void)wide16BitSlots;
    return false;
#endif
}

void NiusAudioBackend::endAudio() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    if (gAudioActive) {
        gI2s.end();
        gAudioActive = false;
    }
    gWide16BitSlots = false;
    gCaptureSlot = -1;
    gBackendStatus = "ESP32 I2S transport is stopped.";
#endif
}

bool NiusAudioBackend::audioActive() {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    return gAudioActive;
#else
    return false;
#endif
}

size_t NiusAudioBackend::writeMonoSamples(const int16_t *samples, size_t sampleCount) {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    if (!gAudioActive || samples == NULL || sampleCount == 0) {
        return 0;
    }

    uint8_t frameBuffer[256];
    size_t sampleIndex = 0;
    size_t samplesWritten = 0;

    while (sampleIndex < sampleCount) {
        size_t chunkSamples = sampleCount - sampleIndex;
        const size_t bytesPerFrame = gWide16BitSlots ? 8U : 4U;
        if (chunkSamples > (sizeof(frameBuffer) / bytesPerFrame)) {
            chunkSamples = sizeof(frameBuffer) / bytesPerFrame;
        }

        for (size_t i = 0; i < chunkSamples; ++i) {
            const int16_t sample = samples[sampleIndex + i];
            const uint8_t low = static_cast<uint8_t>(sample & 0xFF);
            const uint8_t high = static_cast<uint8_t>((sample >> 8) & 0xFF);
            const size_t offset = i * bytesPerFrame;
            if (gWide16BitSlots) {
                // ESP32 DMA words are little-endian. Left-align the logical
                // signed-16 sample in each 32-bit I2S slot, matching the
                // ES8311's standard-I2S MSB position.
                frameBuffer[offset + 0] = 0;
                frameBuffer[offset + 1] = 0;
                frameBuffer[offset + 2] = low;
                frameBuffer[offset + 3] = high;
                frameBuffer[offset + 4] = 0;
                frameBuffer[offset + 5] = 0;
                frameBuffer[offset + 6] = low;
                frameBuffer[offset + 7] = high;
            } else {
                frameBuffer[offset + 0] = low;
                frameBuffer[offset + 1] = high;
                // The signed-16 convenience API carries one logical sample.
                // Duplicate it into both physical slots.
                frameBuffer[offset + 2] = low;
                frameBuffer[offset + 3] = high;
            }
        }

        const size_t bytesRequested = chunkSamples * bytesPerFrame;
        const size_t bytesWritten = gI2s.write(frameBuffer, bytesRequested);
        samplesWritten += bytesWritten / bytesPerFrame;
        if (bytesWritten != bytesRequested) {
            break;
        }

        sampleIndex += chunkSamples;
    }

    return samplesWritten;
#else
    (void)samples;
    (void)sampleCount;
    return 0;
#endif
}

size_t NiusAudioBackend::readMonoSamples(int16_t *samples, size_t sampleCount) {
#if defined(ARDUINO_ARCH_ESP32) || defined(ESP32)
    if (!gAudioActive || samples == NULL || sampleCount == 0) {
        return 0;
    }

    uint8_t frameBuffer[256];
    size_t sampleIndex = 0;

    while (sampleIndex < sampleCount) {
        size_t chunkSamples = sampleCount - sampleIndex;
        const size_t bytesPerFrame = gWide16BitSlots ? 8U : 4U;
        if (chunkSamples > (sizeof(frameBuffer) / bytesPerFrame)) {
            chunkSamples = sizeof(frameBuffer) / bytesPerFrame;
        }

        const size_t bytesRequested = chunkSamples * bytesPerFrame;
        const size_t bytesRead = gI2s.readBytes(reinterpret_cast<char *>(frameBuffer), bytesRequested);
        const size_t framesRead = bytesRead / bytesPerFrame;

        uint64_t leftEnergy = 0;
        uint64_t rightEnergy = 0;
        for (size_t i = 0; i < framesRead; ++i) {
            const size_t offset = i * bytesPerFrame;
            const size_t leftLow = offset + (gWide16BitSlots ? 2U : 0U);
            const size_t rightLow = offset + (gWide16BitSlots ? 6U : 2U);
            const int16_t left = static_cast<int16_t>(
                frameBuffer[leftLow] | (frameBuffer[leftLow + 1] << 8));
            const int16_t right = static_cast<int16_t>(
                frameBuffer[rightLow] | (frameBuffer[rightLow + 1] << 8));
            leftEnergy += left < 0 ? static_cast<uint32_t>(-static_cast<int32_t>(left))
                                  : static_cast<uint32_t>(left);
            rightEnergy += right < 0 ? static_cast<uint32_t>(-static_cast<int32_t>(right))
                                    : static_cast<uint32_t>(right);
        }
        // Mono codecs can drive either standard-I2S slot while the ESP32
        // peripheral returns both. Lock onto the first slot that carries
        // energy instead of assuming that every module uses the left slot.
        if (gCaptureSlot < 0 && (leftEnergy != 0 || rightEnergy != 0)) {
            gCaptureSlot = rightEnergy > leftEnergy ? 1 : 0;
        }

        for (size_t i = 0; i < framesRead; ++i) {
            const size_t offset = i * bytesPerFrame;
            const size_t leftLow = offset + (gWide16BitSlots ? 2U : 0U);
            const size_t rightLow = offset + (gWide16BitSlots ? 6U : 2U);
            const int16_t left = static_cast<int16_t>(
                frameBuffer[leftLow] | (frameBuffer[leftLow + 1] << 8));
            const int16_t right = static_cast<int16_t>(
                frameBuffer[rightLow] | (frameBuffer[rightLow + 1] << 8));
            samples[sampleIndex + i] = gCaptureSlot == 1 ? right : left;
        }

        sampleIndex += framesRead;
        if (framesRead != chunkSamples) {
            break;
        }
    }

    return sampleIndex;
#else
    (void)samples;
    (void)sampleCount;
    return 0;
#endif
}
