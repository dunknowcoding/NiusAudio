// PT8211 basic example.
//
// This sketch starts the DAC path and plays one short default tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;  // Module label: BCK
static const int WS = 13;    // Module label: WS
static const int DIN = 11;   // Module label: DIN, controller audio out

NiusAudioPt8211Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN);            // bit clock, word select, data in
  module.setFormat(16000, 16, 2);           // 16 kHz sample rate, 16-bit samples, 2 channels

  Serial.println("PT8211 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(500);              // play the stored tone for 500 ms
  Serial.println(module.lastMessage());
}

void loop() {
}
