// PCM1808 basic example.
//
// This sketch starts the ADC path and prints one average capture level.

#include <NiusAudio.h>

// Wiring used in this example.
static const int MCLK = 10;      // Chip pin: SCKI
static const int BCLK = 14;      // Chip pin: BCK
static const int WS = 13;        // Chip pin: LRCK
static const int DOUT = 12;      // Chip pin: DOUT, ADC to controller
static const int PDWN = -1;      // Optional power-down pin not connected
static const int FMT0 = -1;      // Optional format pin not connected
static const int FMT1 = -1;      // Optional format pin not connected

NiusAudioPcm1808Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(MCLK, BCLK, WS, DOUT, PDWN, FMT0, FMT1); // master clock, bit clock, word select, ADC data out, power-down, format pins
  module.setFormat(16000, 16, 2);                         // 16 kHz sample rate, 16-bit samples, 2 channels

  Serial.println("PCM1808 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  // The simplest check is whether the module can return a stable level value.
  Serial.print("Average level: ");
  Serial.println(module.captureAverageLevel(128));
}

void loop() {
}
