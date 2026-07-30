# Board Scope

## Scope levels used by NiusAudio

NiusAudio uses three support levels when describing board compatibility for a module family.

- Supported well: the library has a meaningful implementation path for the module's required transport and control interfaces.
- Compile-safe only: the library surface compiles, but NiusAudio does not yet provide a finished transport implementation for that board family.
- Not a practical target: the board family usually lacks the required peripheral path for that module category.

## Board-family summary

### ESP32 series

- Current transport-complete family in NiusAudio.
- Best fit for I2S codecs, I2S DACs, I2S ADCs, and I2S digital microphones.
- Especially suitable when the board exposes flexible pin routing and stable `Wire` plus I2S support.

### Raspberry Pi Pico series

- Compile-safe today.
- Good future fit for I2S DAC and microphone work.
- Not yet transport-complete in the current codebase.

### Raspberry Pi Pico 2 and other RP2350 boards

- Compile-safe today.
- Good future fit for I2S DAC, ADC, and microphone work as RP2350 Arduino cores mature.
- Not yet transport-complete in the current codebase.

### SAMD21 and SAMD51 boards

- Compile-safe today through the generic backend path.
- Good fit for analog helper modules, UART control shells, and future digital-audio work on boards with suitable peripherals.
- Not yet transport-complete in the current codebase.

### Renesas boards such as Uno R4 WiFi and Uno R4 Minima

- Compile-safe today through the generic backend path.
- Good fit for analog helper modules, GPIO control helpers, and UART control shells.
- Not yet transport-complete in the current codebase.

### nRF52 series using ArduinoNRF

- Compile-safe today.
- Good future fit because the local ArduinoNRF package already exposes media-peripheral groundwork.
- Not yet transport-complete in the current codebase.

### STM32 series

- Compile-safe today.
- Good future fit for boards with I2S, SAI, or similar digital audio peripherals.
- Not yet transport-complete in the current codebase.

### Classic AVR Arduino boards such as Uno, Nano, and Mega

- Baseline compile compatibility only.
- Reasonable fit for simpler analog helper modules.
- Not a practical target for modern I2S codec, DAC, ADC, or digital microphone modules.

## Module-family scope

### WeAct ES8311 + NS4150B

- Required features: I2C control, I2S playback, and I2S capture. The ESP32
  route supports either a routed MCLK or an ES8311 BCLK-derived clock.
- Supported well: ESP32 boards with I2S and `Wire`.
- Compile-safe only: RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, Renesas.
- Not a practical target: classic AVR boards without digital audio transport.

### MAX98357A, PCM5102A, PCM5122, PT8211, ES9023, CS4344, and UDA1334A

- Required features: I2S playback.
- Supported well: ESP32 boards with I2S output.
- Compile-safe only: RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, Renesas.
- Not a practical target: boards without I2S output.

### PCM1808, ES7243E, PCM1863, CS5343-class ADC boards

- Required features: I2S capture and, for some boards, stable MCLK.
- Supported well today in the library direction: ESP32 is the primary target.
- Compile-safe only: RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, Renesas.
- Not a practical target: boards without I2S capture.

### INMP441, ICS43434, SPH0645, MSM261S4030H0 digital microphone boards

- Required features: I2S capture.
- Supported well: ESP32 boards with I2S capture.
- Compile-safe only: RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, Renesas.
- Not a practical target: boards without I2S capture.

### WM8960 codec boards

- Required features: I2C control plus bidirectional digital audio transport.
- Supported well in the current library direction: ESP32 is the main near-term target.
- Compile-safe only: RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, Renesas.
- Not a practical target: classic AVR boards without digital audio transport.

### Analog microphone amplifier modules such as MAX9814 and MAX4466

- Required features: analog input.
- Broad fit on boards with stable ADC support, including AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards.
- Best current use in NiusAudio would be sensor-style or level-detection helpers rather than high-fidelity streaming.

### Analog amplifier modules such as PAM8403, MAX98306, TPA3116D2, and LM386

- Required features: analog audio input from a DAC, codec, or line source.
- These are companion output stages, not direct digital-audio endpoints.
- Board fit depends more on the upstream analog source than on the MCU family, so AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards can all be reasonable hosts.

### Wireless audio modules such as KCX_BT_EMITTER, JDY-64, BK3266, and MH-M18

- Required features vary by module: UART control, analog line in or line out, or button-control pins.
- These modules should be scoped per board design instead of assumed universal.
- KCX BT emitter, JDY-64, BK3266, and MH-M18 helper surfaces are now present, but audio-path fit still depends on the exact module board.
- AVR, ESP32, RP2040, RP2350, ArduinoNRF nRF52, STM32, SAMD, and Renesas boards can all host these helpers when they expose the needed UART or GPIO path.
