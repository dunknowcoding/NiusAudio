// KCX BT emitter advanced example.
//
// This sketch demonstrates raw command transmission, optional reboot control,
// and response capture into a small buffer.

#include <NiusAudio.h>

NiusAudioKcxBtEmitterBoard module;
char response[64];

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.useSerial(Serial);      // Use the current serial stream as the control link for this simple example
  module.setResetPin(-1);        // Optional reset pin not connected

  Serial.println("KCX BT emitter advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.sendCommand("AT");     // Send a raw AT-style command line
  module.readResponse(response, sizeof(response), 200); // Read one response line into the local buffer
  Serial.println(response);
}

void loop() {
}