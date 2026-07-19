# Validation Notes

## Current checks

### Hardware check

- WeAct ES8311 + NS4150B module
- ESP32S3 target
- Result: codec control ready, I2S transport ready, tone playback completed, microphone samples captured

### Arduino CLI compile checks

- `arduino:avr:uno` with `examples/WeAct_es8311_basic`
- `arduino:avr:uno` with `examples/es7243e_adv`
- `arduino:avr:uno` with every current module-family `basic` example, including `es9023_basic`, `cs4344_basic`, `pcm1863_basic`, `cs5343_basic`, `pam8403_basic`, `tpa3116d2_basic`, `lm386_basic`, and `jdy_64_basic`
- `esp32:esp32:esp32s3` with the WeAct ES8311 hardware-check path and advanced example build flow
- `esp32:esp32:esp32s3` with both generic I2S input and output examples
- `arduinonrf:nrf52:promicro_nrf52840` with `examples/BasicInfo`
- `arduino:megaavr:uno2018` and `arduino:megaavr:nona4809` with `examples/BasicInfo`
- `arduino:sam:arduino_due_x` with `examples/BasicInfo`
- `arduino:samd:arduino_zero_native`, `arduino:samd:nano_33_iot`, and `arduino:samd:mkrwifi1010` with `examples/BasicInfo`
- `arduino:renesas_uno:unor4wifi` and `arduino:renesas_uno:minima` with `examples/BasicInfo`
- `arduino:zephyr:unoq` with `examples/BasicInfo`
- `rp2040:rp2040:rpipico`, `rp2040:rp2040:rpipico2`, and `rp2040:rp2040:generic_rp2350` with `examples/BasicInfo`

### Build artifact checks

- RP2040 baseline build artifacts generated under `_work/rp2040-basic-build`
- STM32 baseline build artifacts generated under `_work/stm32-basic-build`
- Representative build artifacts now exist under `_work/verify_*` for AVR, megaAVR, SAM, SAMD, Renesas Uno R4, Uno Q, RP2040, RP2350, and ArduinoNRF validation sweeps

## What the current checks prove

- The library is installable as a standard Arduino library.
- The shared public headers compile across the intended family set.
- Every currently cataloged named module family now has at least one AVR baseline compile through the umbrella `NiusAudio.h` include path.
- The generic compile-safe matrix was exercised locally on installed AVR, megaAVR, SAM, SAMD, Renesas, Uno Q, RP2040, RP2350, and ArduinoNRF targets.
- The first codec module can be configured and exercised on real ESP32S3 hardware.
- The current ES8311 control flow and ESP32 transport path are not only compile-time constructs.
- The qualified two-slot transport format, signed 16-bit format rejection, and
  the generic no-register module surface compile against Arduino-ESP32.

## What is not yet claimed

- Full hardware verification on RP2040, nRF52, or STM32 audio transport paths
- Full hardware verification on RP2350, SAMD, Renesas, megaAVR, SAM, or Uno Q targets

These validation notes will grow as more module families are exercised on real hardware.
