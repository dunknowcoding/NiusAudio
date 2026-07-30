// WeAct ES8311 basic example.
//
// This sketch uses the default wiring profile, starts codec control,
// starts audio transport, and plays one short tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int SD = 3;        // Module label: SD
static const int I2C_SDA = 8;   // Module label: SDA
static const int I2C_SCL = 9;   // Module label: SCL
static const int MCLK = -1;     // Use the ES8311 BCLK-derived clock route
static const int BCLK = 14;     // Module label: BCK
static const int DOUT = 12;     // Module label: DO, codec to controller
static const int WS = 13;       // Module label: WS
static const int DIN = 11;      // Module label: DI, controller to codec

NiusAudioWeActEs8311Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  // State every wiring value explicitly so the sketch stays self-contained.
  module.setControlPins(SD, I2C_SDA, I2C_SCL, MCLK); // shutdown, I2C, optional controller MCLK
  module.setAudioPins(BCLK, DOUT, WS, DIN);  // bit clock, codec data out, word select, codec data in
  module.setFormat(16000, 16, 1);            // 16 kHz sample rate, 16-bit samples, mono transport

  Serial.println("WeAct ES8311 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }
  if (!module.beginAudio()) {
    Serial.println(module.lastMessage());
    return;
  }

  // A single short tone is the simplest speaker-path check.
  module.playTone(660, 500);                 // 660 Hz tone for 500 ms
  Serial.println(module.lastMessage());
}

void loop() {
}
