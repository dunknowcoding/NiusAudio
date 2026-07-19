// SPH0645 advanced example.
//
// This sketch uses the right slot and prints both average and peak levels.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14; // Module label: BCLK or SCK
static const int WS = 13;   // Module label: LRCL or WS
static const int DOUT = 12; // Module label: DOUT, microphone to controller
static const int SEL = -1;  // Optional slot select pin not connected

NiusAudioSph0645Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DOUT, SEL); // bit clock, word select, microphone data out, slot select
  module.setFormat(22050, 16, 1);      // 22.05 kHz sample rate, 16-bit samples, mono capture
  module.useRightChannel();

  Serial.println("SPH0645 advanced");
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
