// JDY-64 basic example.
//
// This sketch prepares one raw UART command path.

#include <NiusAudio.h>

NiusAudioJdy64Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.useSerial(Serial);
  module.setUartControlPins(-1, -1);
  module.setButtonPins(-1, -1, -1, -1);

  Serial.println("JDY-64 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.sendCommand("AT");
  Serial.println(module.lastMessage());
}

void loop() {
}
