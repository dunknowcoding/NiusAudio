// MSM261S4030H0 basic example.
//
// This sketch starts the microphone path and prints one average level.

#include <NiusAudio.h>

// Wiring used in this example.
static const int SCK = 14; // Module label: SCK
static const int WS = 13;  // Module label: WS
static const int SD = 12;  // Module label: SD, microphone to controller
static const int LR = -1;  // Optional left/right select pin not connected

NiusAudioMsm261s4030h0Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(SCK, WS, SD, LR);   // bit clock, word select, data out, left/right select
  module.setFormat(16000, 16, 1);    // 16 kHz sample rate, 16-bit samples, mono capture
  module.useLeftChannel();

  Serial.println("MSM261S4030H0 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  Serial.print("Average level: ");
  Serial.println(module.captureAverageLevel(128));
}

void loop() {
}
