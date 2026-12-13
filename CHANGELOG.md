# Changelog

## 0.3.5

- Avoid STM32 device header name collisions in sixteen audio examples.
- Use a 3.3 V starting reference for STM32 MAX4466 and MAX9814 examples.
  Set it to the measured ADC reference and match the active ADC resolution.

## 0.3.4

Correct ESP32-P4 Function EV ES8311 data pins, reject partial captures and validate capture levels.

## 0.3.3

- Add an automatic BCLK-derived ES8311 clock route when `mclkPin` is `-1`.
- Use 32-bit physical I2S slots with left-aligned signed-16 samples for that
  route while keeping the public signed-16 API and existing transports stable.
- Qualify playback, microphone capture, deadline/fault recovery, and repeated
  transport restart on an ESP32-S3 with a WeAct ES8311 + NS4150B module.
- Keep the runtime version string synchronized with the package version.

## 0.3.2

- Detect and lock the active standard-I2S capture slot on stereo ESP32
  transports so mono codec microphones work regardless of left/right slot
  placement.

## 0.3.1

- Relicense the library under Apache-2.0 for standard open-source ecosystem
  distribution, including Arduino Library Manager.

## 0.3.0

- Add generic allocation-free I2S input and output module classes.
- Reject incompatible PCM formats instead of silently packing them as 16-bit.
- Preserve the qualified two-slot ESP32 wire format while treating the
  signed-16 convenience API as one logical sample stream.
- Handle the full signed 16-bit magnitude range in capture helpers.
- Add strict CI, licensing, product documentation, and NobroRTOS integration
  groundwork.

## 0.2.0

- Add the initial module catalog, Arduino examples, ESP32 I2S backend, ES8311
  codec control, playback, and microphone capture.
