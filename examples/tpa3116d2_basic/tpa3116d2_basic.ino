// TPA3116D2 basic example.
//
// This sketch prepares optional control pins for an analog amplifier board.

#include <NiusAudio.h>

static const int MUTE = -1;    // Optional mute pin not connected
static const int STANDBY = -1; // Optional standby pin not connected
static const int powerPin = -1;     // Optional board power pin not connected

NiusAudioTpa3116d2Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(MUTE, STANDBY, powerPin);

  Serial.println("TPA3116D2 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setMuted(false);
  Serial.println(module.lastMessage());
}

void loop() {
}
