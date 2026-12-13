// PAM8403 advanced example.
//
// This sketch demonstrates optional power and enable control.

#include <NiusAudio.h>

static const int EN = 2;   // Optional enable pin
static const int powerPin = -1; // Optional board power pin not connected

NiusAudioPam8403Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(EN, powerPin);

  Serial.println("PAM8403 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setEnabled(false);
  module.setEnabled(true);
  Serial.println(module.lastMessage());
}

void loop() {
}
