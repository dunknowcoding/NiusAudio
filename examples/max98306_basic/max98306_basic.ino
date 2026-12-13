// MAX98306 basic example.
//
// This sketch prepares optional control pins for an analog amplifier module.

#include <NiusAudio.h>

// Wiring used in this example.
static const int SHDN = 2;   // Module label: SHDN
static const int MUTE = -1;  // Optional mute pin not connected
static const int powerPin = -1;   // Optional board power control pin not connected

NiusAudioMax98306Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(SHDN, MUTE, powerPin);   // shutdown pin, mute pin, optional board power pin

  Serial.println("MAX98306 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setEnabled(true);                  // keep the amplifier active
  Serial.println(module.lastMessage());
}

void loop() {
}
