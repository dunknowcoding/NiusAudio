// PCM5102 basic example.
//
// This sketch starts the DAC output path and plays one short default tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;     // Module label: BCK
static const int WS = 13;       // Module label: LCK or LRCK
static const int DIN = 11;      // Module label: DIN
static const int MCLK = 10;     // Module label: SCK when external MCLK is used

NiusAudioPcm5102Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN, MCLK); // bit clock, word select, controller audio out, optional master clock
  module.setFormat(16000, 16, 2);      // 16 kHz sample rate, 16-bit samples, 2 channels

  Serial.println("PCM5102 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(500);          // play the stored tone for 500 ms
  Serial.println(module.lastMessage());
}

void loop() {
}
