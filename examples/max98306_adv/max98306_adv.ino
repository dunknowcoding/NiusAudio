// MAX98306 advanced example.
//
// This sketch demonstrates optional power, shutdown, and mute control.

#include <NiusAudio.h>

// Wiring used in this example.
static const int SHDN = 2;   // Module label: SHDN
static const int MUTE = 3;   // Optional mute pin
static const int powerPin = -1;   // Optional board power control pin not connected

NiusAudioMax98306Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(SHDN, MUTE, powerPin);   // shutdown pin, mute pin, optional board power pin

  Serial.println("MAX98306 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setMuted(true);                    // mute the amplifier output
  module.setMuted(false);                   // unmute again after the short test pulse
  module.setEnabled(true);                  // keep the amplifier active for downstream audio
  Serial.println(module.lastMessage());
}

void loop() {
}
