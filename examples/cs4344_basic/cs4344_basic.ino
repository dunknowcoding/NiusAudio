// CS4344 basic example.
//
// This sketch starts the DAC path and plays one short default tone.

#include <NiusAudio.h>

static const int BCLK = 14;  // Module label: SCLK
static const int WS = 13;    // Module label: LRCK
static const int DIN = 11;   // Module label: SDIN
static const int MCLK = 10;  // Optional MCLK pin when the board expects it

NiusAudioCs4344Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN, MCLK);
  module.setFormat(16000, 16, 2);

  Serial.println("CS4344 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(500);
  Serial.println(module.lastMessage());
}

void loop() {
}
