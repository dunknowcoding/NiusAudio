// CS4344 advanced example.
//
// This sketch changes the sample rate and plays two short tones.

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
  module.setFormat(44100, 16, 2);
  module.setDefaultTone(440, 10000);

  Serial.println("CS4344 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(250);
  module.playTone(659, 250, 7000);
  Serial.println(module.lastMessage());
}

void loop() {
}
