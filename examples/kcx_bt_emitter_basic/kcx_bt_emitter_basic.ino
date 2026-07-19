// KCX BT emitter basic example.
//
// This sketch prepares UART control and sends one raw command line.

#include <NiusAudio.h>

NiusAudioKcxBtEmitterBoard module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.useSerial(Serial);      // Use the current serial stream as the control link for this simple example
  module.setResetPin(-1);        // Optional reset pin not connected

  Serial.println("KCX BT emitter basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.sendCommand("AT");     // Send the simplest raw command line
  Serial.println(module.lastMessage());
}

void loop() {
}
