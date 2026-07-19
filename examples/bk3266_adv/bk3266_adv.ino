// BK3266 advanced example.
//
// This sketch demonstrates playback helpers, EQ control, and response capture.

#include <NiusAudio.h>

NiusAudioBk3266Board module;
char response[64];

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.useSerial(Serial);                 // for real hardware prefer a dedicated module UART
  module.setResetPin(-1);                   // optional reset pin not connected

  Serial.println("BK3266 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.switchToBluetooth();
  module.setEqualizer(NiusAudioBk3266Board::EqualizerRock);
  module.queryVolume();
  module.readResponse(response, sizeof(response), 200); // capture one returned line when the module answers
  Serial.println(response);
}

void loop() {
}
