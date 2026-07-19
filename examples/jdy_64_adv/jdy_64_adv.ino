// JDY-64 advanced example.
//
// This sketch demonstrates button-pulse control and optional response capture.

#include <NiusAudio.h>

static const int PLAY_PAUSE = 2; // Optional play/pause key pin
static const int NEXT = 3;       // Optional next-track key pin
static const int PREVIOUS = 4;   // Optional previous-track key pin
static const int MUTE = 5;       // Optional mute pin

NiusAudioJdy64Board module;
char response[64];

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.useSerial(Serial);
  module.setUartControlPins(-1, -1);
  module.setButtonPins(PLAY_PAUSE, NEXT, PREVIOUS, MUTE);
  module.setPulseMs(120);

  Serial.println("JDY-64 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playPause();
  module.sendCommand("AT");
  module.readResponse(response, sizeof(response), 200);
  Serial.println(response);
}

void loop() {
}
