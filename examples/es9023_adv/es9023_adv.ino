// ES9023 advanced example.
//
// This sketch changes the sample rate and plays two short tones.

#include <NiusAudio.h>

static const int BCLK = 14;  // Module label: BCK
static const int WS = 13;    // Module label: LRCK
static const int DIN = 11;   // Module label: DATA
static const int MCLK = 10;  // Optional MCLK pin when the board expects it

NiusAudioEs9023Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN, MCLK);
  module.setFormat(44100, 16, 2);
  module.setDefaultTone(523, 9000);

  Serial.println("ES9023 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(250);
  module.playTone(784, 250, 7000);
  Serial.println(module.lastMessage());
}

void loop() {
}
