# Module Catalog

## Current implementation status

### Generic no-register I2S modules

- Type: I2S DAC, digital amplifier, ADC, or microphone whose operating mode is
  selected by pins or board straps
- Common output labels: `BCLK`, `WS`/`LRCK`, `DIN`, optional `MCLK`, `EN`, or
  `SD`
- Common input labels: `BCLK`, `WS`/`LRCK`, `DOUT`, optional `MCLK`, `EN`, or
  `PDWN`
- Driver: `NiusAudioGenericI2sOutput` or `NiusAudioGenericI2sInput`
- Current status: transport-backed on ESP32; fixed-size signed 16-bit PCM
  playback/capture and level helpers
- Selection rule: use a named driver whenever a codec or module requires I2C,
  SPI, or UART register programming

This interface-based entry covers compatible storefront variants without
pretending that a seller title defines a new electrical protocol.

Board-scope shorthand used below:

- `RP2040` includes common Pico and Pico W class boards.
- `RP2350` includes Pico 2 class boards and related Arduino-compatible variants.
- `Renesas` includes Uno R4 WiFi, Uno R4 Minima, and similar ArduinoCore-renesas boards.

### WeAct ES8311 + NS4150B

- Type: mono codec board with microphone and speaker path
- Control pins: `SD`, `SDA`, `SCL`, `MC`
- Audio pins: `BCK`, `DO`, `WS`, `DI`
- Current status: implemented and hardware-checked on ESP32S3 transport
- Board scope: supported well on ESP32 with I2S and I2C; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for classic AVR boards without digital audio transport

### MAX98357A amplifier boards

- Type: I2S output-only mono amplifier
- Common pin labels: `VIN`, `GND`, `LRC`, `BCLK`, `DIN`, `GAIN`, `SD`
- Common wiring pattern: `LRC` for word select, `BCLK` for bit clock, `DIN` for controller audio data output
- Common board behavior: no I2C control channel, optional gain and shutdown selection through hardware pins
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S output; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S output

### PCM5102A DAC boards

- Type: I2S output-only stereo DAC
- Common pin labels: `VIN`, `GND`, `BCK`, `DIN`, `LCK`, `SCK`, `FLT`, `XSMT`
- Common wiring pattern: `BCK`, `DIN`, and `LCK` are the main controller connections, while `SCK` may be used when a module expects external master clock
- Common board behavior: line-level analog output rather than speaker-power output
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S output; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S output

### PCM5122 DAC boards

- Type: stereo DAC board with configurable control interface
- Common pin labels: `VIN`, `GND`, `BCK`, `LRCK`, `DIN`, `SCK`, `SDA`, `SCL`, `MODE1`, `MODE2`
- Common wiring pattern: I2S for playback, optional I2C or hardware mode pins for configuration
- Common board behavior: line-level output DAC with more software control than simple transport-only boards
- Current status: driver and examples added
- Board scope: best fit on ESP32 or other boards with I2S output and optional I2C control; not a practical target for classic boards without I2S

### PT8211 DAC boards

- Type: low-cost stereo DAC board
- Common pin labels: `BCK`, `WS`, `DIN`, `VCC`, `GND`, `L`, `R`
- Common wiring pattern: three-wire digital audio input plus analog stereo output
- Common board behavior: simple low-cost DAC path that expects a downstream amplifier or line input stage
- Current status: driver and examples added
- Board scope: supported well on ESP32 with I2S-style output; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for classic AVR boards that cannot feed the required serial audio stream reliably

### ES9023 DAC boards

- Type: stereo DAC board with line-level analog outputs
- Common pin labels: `BCK`, `LRCK`, `DATA`, `MCLK`, `VCC`, `GND`, `L_OUT`, `R_OUT`
- Common wiring pattern: digital audio in, analog stereo out, usually line-level rather than speaker-power output
- Common board behavior: low-cost SABRE DAC boards often placed ahead of analog amplifier stages
- Current status: driver and examples added
- Board scope: supported well on ESP32 with I2S-style playback; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for classic AVR boards without I2S-style playback

### CS4344 DAC boards

- Type: stereo DAC board with simple serial audio input
- Common pin labels: `SCLK`, `LRCK`, `SDIN`, `MCLK`, `AOUTL`, `AOUTR`, `VCC`, `GND`
- Common wiring pattern: digital audio in and filtered analog stereo out
- Common board behavior: stereo DAC module with minimal support circuitry and no rich control plane
- Current status: driver and examples added
- Board scope: supported well on ESP32 with I2S-style playback; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for classic AVR boards without I2S-style playback

### UDA1334A DAC boards

- Type: I2S output-only stereo DAC
- Common pin labels: `VIN`, `GND`, `BCK`, `WS`, `DATA`, `FMT`, `DEEM`
- Common wiring pattern: `BCK`, `WS`, and digital audio input are the main controller connections, while format pins can select I2S or left-justified mode
- Common board behavior: line-level analog output with hardware format selection instead of I2C configuration
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S output; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S output

### PCM1808 ADC boards

- Type: I2S input-only stereo ADC
- Common chip or module labels: `SCKI`, `BCK`, `LRCK`, `DOUT`, `PDWN`, `FMT0`, `FMT1`
- Common wiring pattern: `DOUT` feeds controller audio input, `SCKI` expects stable system clock, `PDWN` controls startup state
- Common board behavior: separate analog and digital power requirements are common on retail boards
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S capture and suitable clocking

### PCM1863 ADC boards

- Type: higher-feature stereo or multi-channel audio ADC board
- Common pin labels: `SDA`, `SCL`, `BCK`, `LRCK`, `DOUT`, `MCLK`, analog input pins, and power rails
- Common wiring pattern: I2C or SPI control plus I2S data output
- Common board behavior: richer audio front-end than simple stereo ADC modules, often with more analog routing options
- Current status: control-and-transport shell driver and examples added
- Board scope: intended first for ESP32-class boards with I2C plus I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas today; not a practical target for classic AVR boards without digital audio capture

### CS5343 ADC boards

- Type: stereo audio ADC board
- Common pin labels: `MCLK`, `SCLK`, `LRCK`, `SDOUT`, analog input pins, `VCC`, `GND`
- Common wiring pattern: audio clocks plus serial audio data out to the controller
- Common board behavior: stereo audio conversion board for line-level capture chains
- Current status: driver and examples added
- Board scope: supported well on ESP32 with I2S-style capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for classic AVR boards without I2S-style capture

### INMP441 microphone boards

- Type: I2S input-only digital microphone
- Common pin labels: `SCK`, `WS`, `SD`, `L/R`, `VDD`, `GND`
- Common wiring pattern: `SD` feeds controller audio input, `L/R` selects left or right channel slot
- Common board behavior: low-voltage digital microphone path, typically 1.8 V to 3.3 V supply range
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S capture

### ICS43434 microphone boards

- Type: I2S input-only digital microphone
- Common pin labels: `WS`, `SCK`, `SD`, `L/R`, `VDD`, `GND`
- Common wiring pattern: same controller-side wiring shape as INMP441-style boards, with slot selection through the `L/R` pin
- Common board behavior: high-SNR digital MEMS microphone path with no separate codec required
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S capture

### SPH0645 microphone boards

- Type: I2S input-only digital microphone
- Common pin labels: `SEL`, `LRCL`, `DOUT`, `BCLK`, `VCC`, `GND`
- Common wiring pattern: `DOUT` feeds controller audio input, `SEL` selects left or right slot, `LRCL` acts as word select
- Common board behavior: digital MEMS microphone that commonly advertises 24-bit output formatting
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S capture

### MSM261S4030H0 microphone boards

- Type: I2S input-only digital microphone
- Common pin labels: `SCK`, `WS`, `SD`, `L/R`, `VDD`, `GND`
- Common wiring pattern: same left/right slot sharing model as other I2S MEMS microphone boards
- Common board behavior: digital microphone modules often used on small breakout boards and voice-input expansion boards
- Current status: board class added, transport-backed on supported platforms
- Board scope: supported well on ESP32 with I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; not a practical target for boards without I2S capture

### MAX9814 microphone amplifier modules

- Type: analog microphone front-end with AGC
- Common pin labels: `VCC`, `GND`, `OUT`, `GAIN`, `AR`
- Common wiring pattern: analog output into an ADC-capable controller pin, with optional gain and attack-release selection
- Common board behavior: good fit for sound-level or voice-detection style projects rather than full digital audio transport
- Current status: analog-input helper driver and examples added
- Board scope: broad fit on boards with analog input support, including classic AVR boards, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas

### MAX4466 microphone amplifier modules

- Type: analog microphone front-end with adjustable gain
- Common pin labels: `VCC`, `GND`, `OUT`
- Common wiring pattern: analog output into an ADC-capable controller pin
- Common board behavior: low-noise analog microphone path with manual gain trim
- Current status: analog-input helper driver and examples added
- Board scope: broad fit on boards with analog input support, including AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas; useful even where I2S is unavailable

### WM8960 codec boards

- Type: stereo codec board with play and record paths
- Common pin labels: `SDA`, `SCL`, `MCLK`, `BCLK`, `LRC`, `DACDAT`, `ADCDAT`
- Common wiring pattern: I2C for control plus I2S for bidirectional audio transport
- Common board behavior: speaker and headphone capable codec family, often with default I2C address `0x1A`
- Current status: control-and-transport shell added, not hardware-verified in this library yet
- Board scope: intended first for ESP32-class boards with I2C plus bidirectional digital audio; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas today; not a practical target for classic AVR boards without digital audio transport

### ES7243E ADC boards

- Type: I2S input-only ADC board with I2C control
- Common pin labels: `SDA`, `SCL`, `MCLK`, `BCLK`, `LRCK`, `DOUT`
- Common wiring pattern: I2C for control and I2S for audio data out to the controller
- Common board behavior: stereo ADC family often paired with external microphones or analog front ends
- Current status: control-and-transport shell added, not hardware-verified in this library yet
- Board scope: intended first for ESP32-class boards with I2C plus I2S capture; compile-safe only on RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas today; not a practical target for classic AVR boards without digital audio capture

### PAM8403 amplifier modules

- Type: analog stereo power amplifier
- Common pin labels: `L_IN`, `R_IN`, `5V`, `GND`, `L_OUT`, `R_OUT`
- Common wiring pattern: analog line input from a DAC or codec output into a speaker-driving amplifier stage
- Common board behavior: downstream analog amplifier companion to DAC modules rather than a digital-audio endpoint by itself
- Current status: GPIO/power helper driver and examples added
- Board scope: broad analog fit across AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards when an upstream analog source is available

### MAX98306 amplifier modules

- Type: analog stereo class-D amplifier
- Common pin labels: `INL+`, `INL-`, `INR+`, `INR-`, `GAIN`, `SHDN`, power rails, and speaker outputs
- Common wiring pattern: analog input stage plus optional gain or shutdown control pins
- Common board behavior: companion amplifier stage for DAC or codec outputs
- Current status: GPIO-control helper driver and examples added
- Board scope: useful across AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards when a valid analog source is already present

### TPA3116D2 amplifier modules

- Type: higher-power analog class-D amplifier boards
- Common pin labels: power rails, left-right audio inputs, mute or shutdown pins, and speaker outputs
- Common wiring pattern: analog line input from DAC or codec output into a larger speaker amplifier stage
- Common board behavior: not a direct digital-audio endpoint, but a power stage paired with DAC or Bluetooth receiver modules
- Current status: GPIO-control helper driver and examples added
- Board scope: broad analog fit across AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards when the upstream source and system power budget are suitable

### LM386 amplifier modules

- Type: low-power analog mono amplifier
- Common pin labels: `VCC`, `GND`, `IN`, `OUT`, and optional gain-network points
- Common wiring pattern: analog signal in and small-speaker output
- Common board behavior: simple companion amplifier for low-power analog output projects
- Current status: GPIO/power helper driver and examples added
- Board scope: broad analog fit across AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards when a usable analog signal is already present

## Planned phase 2 families

### Bluetooth audio transmitter boards

- Example retail family: EGBO Bluetooth 5.3 audio transmitter boards
- Typical role: analog or digital audio bridge into Bluetooth audio sinks
- Common retail notes: 3.5 V to 5 V supply is typical, and listings often recommend careful analog ground routing for cleaner audio
- Public module documentation is less consistent than the wired I2S/I2C families above, so this remains a roadmap note rather than one curated module class in NiusAudio
- Current status: covered today by the more concrete KCX emitter family rather than by one generic transmitter driver

### KCX_BT_EMITTER boards

- Type: Bluetooth audio transmitter boards
- Common pin labels: power, ground, line audio input, and UART `TX` / `RX` pins for AT-style control on some versions
- Common board behavior: transmit line-level stereo audio to Bluetooth sinks such as headphones or speakers
- Current status: control-shell driver and examples added for raw UART-style command flows
- Board scope: best fit on boards that can provide UART control and a clean analog or line-level source

### JDY-64 audio modules

- Type: Bluetooth audio modules with control and playback features
- Common pin labels: power, ground, left and right audio, mute or key pins, and sometimes UART or BLE-related control pins
- Common board behavior: wireless audio endpoint or bridge with richer built-in functions than bare transmitter boards
- Current status: UART/button-control shell driver and examples added
- Board scope: broad MCU fit on AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards when the needed UART or GPIO control path is exposed

### BK3266 audio modules

- Type: Bluetooth audio SoC modules and receiver boards
- Common pin labels: power, analog audio pins, UART control pins, and sometimes key pins or status outputs
- Common board behavior: receiver-oriented modules often controlled with UART or AT-style command sets
- Current status: UART control-shell driver and examples added
- Board scope: best fit on boards with UART control and a matching analog or digital audio integration path

### MH-M18 family boards

- Type: Bluetooth audio receiver boards
- Common pin labels: power, ground, left-right audio out, and button-control pins such as play/pause, next, previous, and volume
- Common board behavior: compact wireless audio receiver modules often paired with analog amplifier boards
- Current status: button-control shell driver and examples added
- Board scope: broad MCU fit for simple button control, but audio integration still depends on the downstream analog amplifier or DAC path

## Design grouping

- Codec boards: ES8311-class boards with I2C plus I2S
- Output boards: MAX98357A, PCM5102A, PCM5122, PT8211, UDA1334A, ES9023, and CS4344 class boards
- Input boards: PCM1808, PCM1863, CS5343, INMP441, ICS43434, SPH0645, MSM261S4030H0, MAX9814, MAX4466, and ES7243E class boards
- Full codec boards: ES8311 and WM8960 class boards
- Companion analog amplifier boards: PAM8403, MAX98306, TPA3116D2, and LM386 class boards
- Wireless bridge boards: KCX_BT_EMITTER, JDY-64, BK3266, MH-M18, and similar Bluetooth audio modules
