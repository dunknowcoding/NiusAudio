// BK3266 basic example.
//
// This sketch prepares UART control and sends one simple query.

#include <NiusAudio.h>

NiusAudioBk3266Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.useSerial(Serial);                 // for real hardware prefer a dedicated module UART
  module.setResetPin(-1);                   // optional reset pin not connected

  Serial.println("BK3266 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.queryName();                       // request the module Bluetooth name
  Serial.println(module.lastMessage());
}

void loop() {
}
