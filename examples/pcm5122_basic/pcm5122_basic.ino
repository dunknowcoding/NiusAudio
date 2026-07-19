// PCM5122 basic example.
//
// This sketch starts the DAC path and plays one short default tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int I2C_SDA = 8;    // Module label: SDA
static const int I2C_SCL = 9;    // Module label: SCL
static const int ADDRESS = 0x4C; // Common default I2C address for PCM51xx devices
static const int MODE1 = -1;     // Optional hardware mode pin not connected
static const int MODE2 = -1;     // Optional hardware mode pin not connected
static const int BCLK = 14;      // Module label: BCK
static const int WS = 13;        // Module label: LRCK or WSEL
static const int DIN = 11;       // Module label: DIN, controller audio out
static const int MCLK = -1;      // External master clock not used in this example

NiusAudioPcm5122Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS, MODE1, MODE2); // SDA pin, SCL pin, I2C address, optional mode pins
  module.setAudioPins(BCLK, WS, DIN, MCLK);                       // bit clock, word select, data in, optional master clock
  module.setFormat(16000, 16, 2);                                 // 16 kHz sample rate, 16-bit samples, 2 channels
  module.useHardwareMode();                                       // keep the board in hardware mode for the simplest start

  Serial.println("PCM5122 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }
  if (!module.beginAudio()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(500);                                    // play the stored tone for 500 ms
  Serial.println(module.lastMessage());
}

void loop() {
}
