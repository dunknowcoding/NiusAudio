// TPA3116D2 advanced example.
//
// This sketch demonstrates optional mute and standby control.

#include <NiusAudio.h>

static const int MUTE = 2;     // Optional mute pin
static const int STANDBY = 3;  // Optional standby pin
static const int powerPin = -1;     // Optional board power pin not connected

NiusAudioTpa3116d2Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(MUTE, STANDBY, powerPin);

  Serial.println("TPA3116D2 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setStandby(true);
  module.setStandby(false);
  module.setMuted(false);
  Serial.println(module.lastMessage());
}

void loop() {
}
