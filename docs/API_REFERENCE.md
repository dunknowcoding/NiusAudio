# API Reference

## Overview

NiusAudio is organized around small Arduino-style board classes.

Most sketches follow this pattern:

1. Declare wiring constants in the sketch.
2. Construct the module driver object.
3. Set pins with `setPins(...)` or `setControlPins(...)` plus `setAudioPins(...)`.
4. Set the transport format with `setFormat(...)`.
5. Call `begin()` for control-only setup.
6. Call `beginAudio()` when the module also needs a running audio transport.
7. Use helpers such as `playTone()`, `writeSamples()`, `readSamples()`, `captureAverageLevel()`, or module-specific control functions.

Board-scope shorthand used below:

- Digital-audio sections that say `compile-safe only` should be read as RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas unless the section states a narrower limit.
- `RP2040` covers common Pico and Pico W boards.
- `RP2350` covers Pico 2 class boards and related Arduino-compatible variants.
- `Renesas` covers Uno R4 WiFi, Uno R4 Minima, and similar ArduinoCore-renesas boards.

## Shared Types

### `NiusAudioPins`

Purpose:
Stores the current pin mapping used by a module driver.

Important fields:

- `sdPin`: shutdown or enable pin when a module exposes one.
- `sdaPin` and `sclPin`: I2C control pins.
- `mclkPin`: master clock pin when a module needs one.
- `bclkPin`: I2S bit clock pin.
- `doutPin`: audio data from module to controller.
- `wsPin`: I2S word select or left-right clock pin.
- `dinPin`: audio data from controller to module.
- `powerPin`: explicit power or power-down control pin when a module exposes one.
- `mutePin`: explicit mute control pin when a module exposes one.

### `NiusAudioFormat`

Purpose:
Describes the sample format requested by the sketch.

Fields:

- `sampleRate`: sample rate in Hz, such as `16000`, `22050`, `44100`, or `48000`.
- `bitsPerSample`: common values are `16`, `24`, or `32`.
- `channelCount`: `1` for mono or `2` for stereo.

## Global Helper

### `NiusAudio`

Use this helper when a sketch wants generic capability checks before it selects a board class.

Functions:

- `const char *libraryVersion()` returns the current library version string.
- `const char *platformName()` returns a short human-readable platform name selected by the backend.
- `const char *backendStatus()` returns a short status string that summarizes the current backend implementation.
- `bool supportsPlayback()` returns `true` when the current backend can send audio samples.
- `bool supportsRecording()` returns `true` when the current backend can capture audio samples.
- `bool supportsCodecControl()` returns `true` when codec or module control functions are available.

Example:

```cpp
Serial.println(NiusAudio::libraryVersion());
Serial.println(NiusAudio::platformName());
Serial.println(NiusAudio::backendStatus());
```

## Common Function Pattern

### `setFormat(sampleRate, bitsPerSample, channelCount)`

Appears across most modules.

Parameters:

- `sampleRate`: number of samples per second in Hz.
- `bitsPerSample`: bit width of each sample.
- `channelCount`: `1` for mono or `2` for stereo.

Example:

```cpp
module.setFormat(16000, 16, 1);
```

Meaning:

- `16000`: 16 kHz sample rate.
- `16`: 16-bit sample width.
- `1`: mono audio.

Notes:

- For simple voice or sound-sensor style projects, `16000, 16, 1` is a practical starting point.
- Stereo DAC or ADC boards often use `2` channels.
- Some boards can transport wider sample widths than the current library examples use.

## Module Families

### Generic I2S output

Header:

- `src/modules/generic_i2s_output/NiusAudioGenericI2sOutput.h`

Purpose:
Playback for DAC and digital-amplifier modules whose audio mode is selected by
hardware straps and therefore needs no register-control driver.

Main functions:

- `setPins(bclkPin, wsPin, dinPin, mclkPin = -1, enablePin = -1)`
- `setFormat(sampleRate, bitsPerSample = 16, channelCount = 2)`
- `begin()`
- `writeSamples(samples, sampleCount)`
- `playTone(frequencyHz, durationMs, amplitude = 12000)`
- `endAudio()`
- `audioReady()`
- `lastMessage()`

The PCM convenience API accepts signed 16-bit samples. A different configured
width fails at `begin()` instead of emitting a differently packed stream.

### Generic I2S input

Header:

- `src/modules/generic_i2s_input/NiusAudioGenericI2sInput.h`

Purpose:
Capture for ADC and digital-microphone modules whose mode and channel slot are
selected by hardware straps.

Main functions:

- `setPins(bclkPin, wsPin, doutPin, mclkPin = -1, enablePin = -1)`
- `setFormat(sampleRate, bitsPerSample = 16, channelCount = 1)`
- `begin()`
- `readSamples(samples, sampleCount)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`
- `endAudio()`
- `audioReady()`
- `lastMessage()`

The level helpers use fixed 64-sample stack frames and correctly handle the
full signed 16-bit range.

### WeAct ES8311 + NS4150B

Header:

- `src/modules/weact_es8311_ns4150b/NiusAudioWeActEs8311.h`

Purpose:
Mono codec board with both playback and capture paths.

Board scope:

- Supported well: ESP32 boards with I2S plus `Wire`.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: classic boards without digital audio transport.

Main functions:

- `setControlPins(sdPin, sdaPin, sclPin, mclkPin)`
- `setAudioPins(bclkPin, doutPin, wsPin, dinPin)`
- `setFormat(sampleRate, bitsPerSample, channelCount)`
- `setCodecAddress(address)`
- `useWire(wire)`
- `begin()`
- `beginAudio()`
- `endAudio()`
- `setOutputVolume(percent)`
- `setMuted(enabled)`
- `setMicrophoneGainLevel(level)`
- `writeSamples(samples, sampleCount)`
- `readSamples(samples, sampleCount)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`
- `playTone(frequencyHz, durationMs, amplitude = 12000)`
- `playAndCaptureTone(frequencyHz, durationMs, amplitude, averageLevel, peakLevel)`
  plays the tone and then calculates both levels from the same 256 captured
  samples. If either level was requested but capture is short, the function
  returns false and leaves the requested levels unchanged. With both output
  pointers null, it performs playback only. This is not a synchronized capture
  or an acoustic loopback measurement.

Important parameters:

- `percent` in `setOutputVolume(percent)` is `0` to `100`.
- `level` in `setMicrophoneGainLevel(level)` is a codec gain step index, not dB.
- `frequencyHz` is the tone frequency.
- `durationMs` is the playback duration in milliseconds.
- `amplitude` is the PCM peak amplitude.
- `mclkPin` selects the clock route: use a routed controller MCLK pin, or `-1`
  for the ES8311 BCLK-derived route. The BCLK-derived route automatically uses
  32-bit physical I2S slots and keeps `writeSamples` / `readSamples` signed-16.

Typical use:

```cpp
module.setControlPins(SD, I2C_SDA, I2C_SCL, -1);
module.setAudioPins(BCLK, DOUT, WS, DIN);
module.setFormat(16000, 16, 1);
module.begin();
module.beginAudio();
module.setOutputVolume(75);
module.playTone(660, 500, 12000);
```

### MAX98357A

Header:

- `src/modules/max98357/NiusAudioMax98357.h`

Purpose:
Simple I2S amplifier board.

Board scope:

- Supported well: ESP32 boards with I2S output.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: boards without I2S output.

Main functions:

- `setPins(bclkPin, wsPin, dinPin, sdPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 1)`
- `setDefaultTone(frequencyHz, amplitude = 12000)`
- `setEnabled(enabled)`
- `begin()`
- `endAudio()`
- `playTone(frequencyHz, durationMs, amplitude = 12000)`
- `playDefaultTone(durationMs)`
- `writeSamples(samples, sampleCount)`

Notes:

- `sdPin` may be `-1` if the module has no user-wired shutdown pin.
- This module amplifies digital audio but does not provide codec-style I2C control.

### PCM5102A

Header:

- `src/modules/pcm5102/NiusAudioPcm5102.h`

Purpose:
Stereo I2S DAC board.

Board scope:

- Supported well: ESP32 boards with I2S output.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: boards without I2S output.

Main functions:

- `setPins(bclkPin, wsPin, dinPin, mclkPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `setDefaultTone(frequencyHz, amplitude = 12000)`
- `begin()`
- `playTone(...)`
- `playDefaultTone(...)`
- `writeSamples(...)`

Notes:

- `mclkPin` may be left as `-1` when the board does not need an external master clock.

### PCM5122

Header:

- `src/modules/pcm5122/NiusAudioPcm5122.h`

Purpose:
Stereo DAC board with I2S transport and optional I2C control.

Board scope:

- Intended first for ESP32-class boards with I2S output and optional `Wire` control.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32 today.
- Not a practical target: boards without I2S output.

Main functions:

- `setControlPins(sdaPin, sclPin, address = 0x4C, mode1Pin = -1, mode2Pin = -1)`
- `setAudioPins(bclkPin, wsPin, dinPin, mclkPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `useHardwareMode()`
- `useI2cMode()`
- `useI2sFormat()`
- `useLeftJustifiedFormat()`
- `useRightJustifiedFormat()`
- `useTdmFormat()`
- `setDefaultTone(frequencyHz, amplitude = 12000)`
- `setVolumeDb(leftDb, rightDb)`
- `setMuted(enabled)`
- `setDeEmphasisEnabled(enabled)`
- `setAutoMuteEnabled(enabled)`
- `setPllEnabled(enabled)`
- `begin()`
- `beginAudio()`
- `endAudio()`
- `playTone(...)`
- `playDefaultTone(...)`
- `writeSamples(...)`

Notes:

- `address` defaults to `0x4C`, a common PCM51xx address.
- `mode1Pin` and `mode2Pin` are optional board-strap pins for hardware versus control mode.
- `setVolumeDb(leftDb, rightDb)` uses dB values rather than a simple percentage.

### PT8211

Header:

- `src/modules/pt8211/NiusAudioPt8211.h`

Purpose:
Low-cost stereo DAC board with a simple serial-audio input path.

Board scope:

- Supported well: ESP32 boards with I2S-style output.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: boards without digital audio output.

Main functions:

- `setPins(bclkPin, wsPin, dinPin)`
- `setFormat(sampleRate, bitsPerSample = 16, channelCount = 2)`
- `setDefaultTone(frequencyHz, amplitude = 12000)`
- `begin()`
- `endAudio()`
- `playTone(...)`
- `playDefaultTone(...)`
- `writeSamples(...)`

Notes:

- PT8211 boards are usually paired with a downstream analog amplifier stage.
- This helper follows the current transport backend shape and does not add a separate control plane.

### ES9023

Header:

- `src/modules/es9023/NiusAudioEs9023.h`

Purpose:
Stereo DAC board with line-level output and a simple serial-audio input path.

Board scope:

- Supported well: ESP32 boards with I2S-style output.
- Compile-safe only: see the board-scope shorthand above.
- Not a practical target: boards without digital audio output.

Main functions:

- `setPins(bclkPin, wsPin, dinPin, mclkPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `setDefaultTone(frequencyHz, amplitude = 12000)`
- `begin()`
- `endAudio()`
- `playTone(...)`
- `playDefaultTone(...)`
- `writeSamples(...)`

### CS4344

Header:

- `src/modules/cs4344/NiusAudioCs4344.h`

Purpose:
Stereo DAC board with a simple serial-audio input path and filtered analog output.

Board scope:

- Supported well: ESP32 boards with I2S-style output.
- Compile-safe only: see the board-scope shorthand above.
- Not a practical target: boards without digital audio output.

Main functions:

- `setPins(bclkPin, wsPin, dinPin, mclkPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `setDefaultTone(frequencyHz, amplitude = 12000)`
- `begin()`
- `endAudio()`
- `playTone(...)`
- `playDefaultTone(...)`
- `writeSamples(...)`

### UDA1334A

Header:

- `src/modules/uda1334a/NiusAudioUda1334a.h`

Purpose:
Stereo DAC with hardware mode pins instead of I2C control.

Board scope:

- Supported well: ESP32 boards with I2S output.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: boards without I2S output.

Main functions:

- `setPins(bclkPin, wsPin, dinPin, formatPin0 = -1, formatPin1 = -1, deEmphasisPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `useI2sFormat()`
- `useLeftJustifiedFormat()`
- `setDeEmphasisEnabled(enabled)`
- `setDefaultTone(...)`
- `begin()`
- `playTone(...)`
- `playDefaultTone(...)`
- `writeSamples(...)`

### PCM1808

Header:

- `src/modules/pcm1808/NiusAudioPcm1808.h`

Purpose:
Stereo ADC board with I2S output.

Board scope:

- Supported well: ESP32 boards with I2S capture and suitable clocking.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: boards without I2S capture.

Main functions:

- `setPins(mclkPin, bclkPin, wsPin, doutPin, pdwnPin = -1, fmt0Pin = -1, fmt1Pin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `useI2sFormat()`
- `useLeftJustifiedFormat()`
- `setPoweredDown(enabled)`
- `begin()`
- `endAudio()`
- `readSamples(samples, sampleCount)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`

### PCM1863

Header:

- `src/modules/pcm1863/NiusAudioPcm1863.h`

Purpose:
Higher-feature ADC shell with I2C control probing plus I2S-style capture transport.

Board scope:

- Intended first for ESP32-class boards with I2C plus I2S capture.
- Compile-safe only: see the board-scope shorthand above.
- Not a practical target: classic AVR boards without digital audio capture.

Main functions:

- `setControlPins(sdaPin, sclPin, address = 0x4A, pdnPin = -1)`
- `setAudioPins(mclkPin, bclkPin, wsPin, doutPin)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `setInputGainDb(inputGainDb)`
- `inputGainDb()`
- `setPoweredDown(enabled)`
- `begin()`
- `beginAudio()`
- `endAudio()`
- `readSamples(...)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`

Notes:

- The current implementation is a control-and-transport shell: it probes the ADC over I2C and stores gain intent, but it is not yet a full register-programmed PCM1863 bring-up.

### CS5343

Header:

- `src/modules/cs5343/NiusAudioCs5343.h`

Purpose:
Stereo ADC shell with I2S-style capture transport and optional board power control.

Board scope:

- Supported well: ESP32 boards with I2S-style capture.
- Compile-safe only: see the board-scope shorthand above.
- Not a practical target: classic AVR boards without digital audio capture.

Main functions:

- `setPins(mclkPin, bclkPin, wsPin, doutPin, powerPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `setPowered(enabled)`
- `begin()`
- `endAudio()`
- `readSamples(...)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`

### Digital microphone family

Headers:

- `src/modules/inmp441/NiusAudioInmp441.h`
- `src/modules/ics43434/NiusAudioIcs43434.h`
- `src/modules/sph0645/NiusAudioSph0645.h`
- `src/modules/msm261s4030h0/NiusAudioMsm261s4030h0.h`

Purpose:
Shared I2S digital microphone family with the same capture-oriented API shape.

Board scope:

- Supported well: ESP32 boards with I2S capture.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32.
- Not a practical target: boards without I2S capture.

Shared functions:

- `setPins(sckPin, wsPin, sdPin, leftRightPin = -1)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 1)`
- `setChannelPin(leftRightPin)`
- `useLeftChannel()`
- `useRightChannel()`
- `begin()`
- `endAudio()`
- `readSamples(samples, sampleCount)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`

Typical use:

```cpp
module.setPins(SCK, WS, SD, LR);
module.setFormat(16000, 16, 1);
module.useLeftChannel();
module.begin();
Serial.println(module.captureAverageLevel(128));
```

### WM8960

Header:

- `src/modules/wm8960/NiusAudioWm8960.h`

Purpose:
Stereo codec board with configurable input path, playback path, and internal loopback.

Board scope:

- Intended first for ESP32-class boards with I2C plus bidirectional digital audio.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32 today.
- Not a practical target: classic boards without digital audio transport.

Main functions:

- `setControlPins(sdaPin, sclPin, address = 0x1A)`
- `setAudioPins(mclkPin, bclkPin, wsPin, doutPin, dinPin)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `useInputPath(InputMic1 | InputMic2 | InputMic3)`
- `setHeadphoneEnabled(enabled)`
- `setSpeakerEnabled(enabled)`
- `setOutputVolume(volume)`
- `setInputVolume(volume)`
- `setMuted(enabled)`
- `setLoopbackEnabled(enabled)`
- `begin()`
- `beginAudio()`
- `writeSamples(...)`
- `readSamples(...)`

Notes:

- Volume values use codec register-scale values, not percentages.
- `setLoopbackEnabled(true)` is useful when a user wants an internal codec path without separate DSP logic.

### ES7243E

Header:

- `src/modules/es7243e/NiusAudioEs7243e.h`

Purpose:
Stereo ADC with I2C control plus I2S data output.

Board scope:

- Intended first for ESP32-class boards with I2C plus I2S capture.
- Compile-safe only: RP2040, ArduinoNRF nRF52, STM32 today.
- Not a practical target: classic boards without digital audio capture.

Main functions:

- `setControlPins(sdaPin, sclPin, address = 0x13)`
- `setAudioPins(mclkPin, bclkPin, wsPin, doutPin)`
- `setFormat(sampleRate, bitsPerSample, channelCount = 2)`
- `setMicGainDb(micGainDb)`
- `micGainDb()`
- `begin()`
- `beginAudio()`
- `readSamples(...)`

Example:

```cpp
module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS);
module.setAudioPins(MCLK, BCLK, WS, DOUT);
module.setFormat(16000, 16, 2);
module.setMicGainDb(30.0f);
module.begin();
module.beginAudio();
```

### MAX9814

Header:

- `src/modules/max9814/NiusAudioMax9814.h`

Purpose:
Analog microphone front-end with AGC and optional gain or attack-release control pins.

Board scope:

- Broad fit on boards with analog input support.
- Especially useful when a board does not have I2S audio peripherals.

Main functions:

- `setPins(outPin, powerPin = -1)`
- `setControlPins(gainPin = -1, attackReleasePin = -1, enablePin = -1)`
- `setReferenceVoltage(referenceVoltage)`
- `setSampleWindowMs(sampleWindowMs)`
- `setGainMode(Gain40dB | Gain50dB | Gain60dB)`
- `setAttackReleaseMode(AttackRelease1To500 | AttackRelease1To2000 | AttackRelease1To4000)`
- `begin()`
- `readRaw()`
- `calibrateCenter(sampleCount = 64)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`
- `capturePeakToPeak()`
- `toVolts(reading)`

Typical use:

```cpp
module.setPins(OUT, PWR);
module.setReferenceVoltage(5.0f);
module.begin();
module.calibrateCenter(64);
Serial.println(module.capturePeakToPeak());
```

### MAX98306

Header:

- `src/modules/max98306/NiusAudioMax98306.h`

Purpose:
GPIO-control helper for analog class-D amplifier boards that expose shutdown, mute, or power control pins.

Board scope:

- Broad fit when a board already has a valid analog audio source.
- Not a direct digital-audio endpoint by itself.

Main functions:

- `setControlPins(shutdownPin = -1, mutePin = -1, powerPin = -1)`
- `begin()`
- `setEnabled(enabled)`
- `setMuted(enabled)`
- `setPowered(enabled)`

Notes:

- Use `-1` for optional control pins that are not connected on a breakout board.
- This module manages control pins only; it does not generate audio data.

### PAM8403

Header:

- `src/modules/pam8403/NiusAudioPam8403.h`

Purpose:
Simple helper for PAM8403 amplifier boards that expose optional enable or board-power control pins.

Board scope:

- Broad fit when a board already has a valid analog audio source.
- Useful on AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards.

Main functions:

- `setControlPins(enablePin = -1, powerPin = -1)`
- `begin()`
- `setEnabled(enabled)`
- `setPowered(enabled)`

### TPA3116D2

Header:

- `src/modules/tpa3116d2/NiusAudioTpa3116d2.h`

Purpose:
GPIO-control helper for higher-power analog amplifier boards that expose mute, standby, or power pins.

Board scope:

- Broad fit when a board already has a valid analog audio source.
- Useful on AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards.

Main functions:

- `setControlPins(mutePin = -1, standbyPin = -1, powerPin = -1)`
- `begin()`
- `setMuted(enabled)`
- `setStandby(enabled)`
- `setPowered(enabled)`

### LM386

Header:

- `src/modules/lm386/NiusAudioLm386.h`

Purpose:
Simple helper for low-power analog amplifier boards that expose optional enable or board-power control pins.

Board scope:

- Broad fit when a board already has a valid analog audio source.
- Useful on AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards.

Main functions:

- `setControlPins(enablePin = -1, powerPin = -1)`
- `begin()`
- `setEnabled(enabled)`
- `setPowered(enabled)`

### MAX4466

Header:

- `src/modules/max4466/NiusAudioMax4466.h`

Purpose:
Analog microphone front-end with a simple adjustable-gain analog output.

Board scope:

- Broad fit on boards with analog input support.
- Useful even where no digital audio transport exists.

Main functions:

- `setPins(outPin, powerPin = -1)`
- `setReferenceVoltage(referenceVoltage)`
- `setSampleWindowMs(sampleWindowMs)`
- `begin()`
- `readRaw()`
- `calibrateCenter(sampleCount = 64)`
- `captureAverageLevel(sampleCount = 128)`
- `capturePeakLevel(sampleCount = 128)`
- `capturePeakToPeak()`
- `toVolts(reading)`

### BK3266

Header:

- `src/modules/bk3266/NiusAudioBk3266.h`

Purpose:
UART command shell for BK3266 Bluetooth audio modules with playback, query, and EQ helpers.

Board scope:

- Broad MCU fit on boards that can provide a UART control path.
- Audio integration still depends on the specific BK3266 board design and downstream analog or digital path.

Main functions:

- `useSerial(serial)`
- `setResetPin(resetPin)`
- `begin()`
- `reboot()`
- `sendATCommand(command)`
- `sendBTCommand(command)`
- `sendCOMCommand(command)`
- `playPause()`
- `play()`
- `pause()`
- `nextTrack()`
- `previousTrack()`
- `volumeUp()`
- `volumeDown()`
- `setVolume(volume)`
- `switchToBluetooth()`
- `switchToAux()`
- `queryVolume()`
- `queryName()`
- `queryAddress()`
- `queryPinCode()`
- `queryConnectionStatus()`
- `setEqualizer(...)`
- `queryEqualizer()`
- `querySongName()`
- `querySongTime()`
- `readResponse(buffer, bufferLength, timeoutMs = 200)`

Notes:

- The BK3266 query helpers use the `BT+` and `COM+` command forms documented for BK3266-class firmware.
- `setVolume(volume)` clamps the request to the common `0` to `16` BK3266 range.

### MH-M18

Header:

- `src/modules/mh_m18/NiusAudioMhM18.h`

Purpose:
Button-style control shell for Bluetooth audio receiver boards in the MH-M18 family.

Board scope:

- Broad MCU fit for simple button control.
- Audio integration still depends on the downstream analog amplifier or DAC path.

Main functions:

- `setControlPins(playPausePin, nextPin, previousPin, volumeUpPin, volumeDownPin, powerPin = -1)`
- `setPulseMs(pulseMs)`
- `begin()`
- `setPowered(enabled)`
- `playPause()`
- `nextTrack()`
- `previousTrack()`
- `volumeUp()`
- `volumeDown()`

### KCX BT Emitter

Header:

- `src/modules/kcx_bt_emitter/NiusAudioKcxBtEmitter.h`

Purpose:
UART-style control shell for KCX BT emitter modules that expose raw command access.

Board scope:

- Best fit on boards that can provide UART control and a clean line-level audio source.

Main functions:

- `useSerial(serial)`
- `setResetPin(resetPin)`
- `begin()`
- `reboot()`
- `sendCommand(command)`
- `readResponse(buffer, bufferLength, timeoutMs = 200)`

### JDY-64

Header:

- `src/modules/jdy_64/NiusAudioJdy64.h`

Purpose:
Hybrid UART and button-control shell for JDY-64 audio modules whose exposed control surfaces vary by carrier board.

Board scope:

- Broad MCU fit when a board can provide UART control, GPIO button pulses, or both.
- Audio integration still depends on the exact JDY-64 carrier board and downstream analog path.

Main functions:

- `useSerial(serial)`
- `setUartControlPins(resetPin = -1, powerPin = -1)`
- `setButtonPins(playPausePin = -1, nextPin = -1, previousPin = -1, mutePin = -1)`
- `setPulseMs(pulseMs)`
- `begin()`
- `reboot()`
- `sendCommand(command)`
- `readResponse(buffer, bufferLength, timeoutMs = 200)`
- `setPowered(enabled)`
- `setMuted(enabled)`
- `playPause()`
- `nextTrack()`
- `previousTrack()`

## Usage Notes

- Use `-1` for optional pins that are not connected on a board.
- Prefer the module examples as the first wiring reference because every example now declares its wiring explicitly.
- Use the `basic` examples first when testing a new board.
- Move to the `adv` examples when you want to adjust gain, routing, tone generation, or capture helpers.
- Check [docs/BOARD_SCOPE.md](BOARD_SCOPE.md) before selecting a module for a board family, because some modules are transport-complete only on ESP32 in the current codebase.
