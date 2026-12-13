// CS5343 advanced example.
//
// This sketch captures a short sample window and reports the peak level.

#include <NiusAudio.h>

static const int MCLK = 10;  // Chip pin: MCLK
static const int BCLK = 14;  // Chip pin: SCLK
static const int WS = 13;    // Chip pin: LRCK
static const int DOUT = 12;  // Chip pin: SDOUT, ADC to controller
static const int powerPin = -1;   // Optional board power pin not connected

NiusAudioCs5343Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(MCLK, BCLK, WS, DOUT, powerPin);
  module.setFormat(16000, 16, 2);

  Serial.println("CS5343 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  Serial.print("Peak level: ");
  Serial.println(module.capturePeakLevel(128));
}

void loop() {
}
