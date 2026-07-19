// INMP441 advanced example.
//
// This sketch switches to the right slot, changes the sample rate,
// and prints both average and peak levels.

#include <NiusAudio.h>

// Wiring used in this example.
static const int SCK = 14; // Module label: SCK
static const int WS = 13;  // Module label: WS
static const int SD = 12;  // Module label: SD, microphone to controller
static const int LR = -1;  // Optional left/right select pin not connected

NiusAudioInmp441Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(SCK, WS, SD, LR);   // bit clock, word select, data out, left/right select
  module.setFormat(22050, 16, 1);    // 22.05 kHz sample rate, 16-bit samples, mono capture
  module.useRightChannel();

  Serial.println("INMP441 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  Serial.print("Average level: ");
  Serial.println(module.captureAverageLevel(256));
  Serial.print("Peak level: ");
  Serial.println(module.capturePeakLevel(256));
}

void loop() {
}
