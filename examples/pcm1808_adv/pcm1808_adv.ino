// PCM1808 advanced example.
//
// This sketch exposes format selection, power control, direct sample capture,
// and both average and peak level helpers.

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
int16_t samples[64];

void setup() {
  Serial.begin(115200);
  delay(2000);

  // The advanced setup shows the full pin and format-control surface.
  module.setPins(MCLK, BCLK, WS, DOUT, PDWN, FMT0, FMT1); // master clock, bit clock, word select, ADC data out, power-down, format pins
  module.setFormat(16000, 16, 2);                         // 16 kHz sample rate, 16-bit samples, 2 channels
  module.useI2sFormat();
  module.setPoweredDown(false);

  Serial.println("PCM1808 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  const size_t count = module.readSamples(samples, 64);
  Serial.print("Captured samples: ");
  Serial.println(count);
  Serial.print("Average level: ");
  Serial.println(module.captureAverageLevel(128));
  Serial.print("Peak level: ");
  Serial.println(module.capturePeakLevel(128));
}

void loop() {
}
