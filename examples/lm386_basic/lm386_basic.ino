// LM386 basic example.
//
// This sketch prepares optional control pins for an analog amplifier board.

#include <NiusAudio.h>

static const int EN = -1;  // Optional enable pin not connected on many boards
static const int powerPin = -1; // Optional board power pin not connected

NiusAudioLm386Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(EN, powerPin);

  Serial.println("LM386 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setEnabled(true);
  Serial.println(module.lastMessage());
}

void loop() {
}
