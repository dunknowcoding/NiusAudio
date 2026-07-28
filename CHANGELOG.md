# Changelog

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
