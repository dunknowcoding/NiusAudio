// MAX98357 advanced example.
//
// This sketch shows custom pins, a custom default tone, manual enable control,
// and direct sample writes after two tone checks.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;      // Module label: BCLK
static const int LRC = 13;       // Module label: LRC or LRCLK
static const int DIN = 11;       // Module label: DIN
static const int SD = -1;        // Optional shutdown pin not connected

NiusAudioMax98357Board module;
int16_t customWave[96];

void setup() {
  Serial.begin(115200);
  delay(2000);

  // These values are easy to replace when a board uses different I2S pins.
  module.setPins(BCLK, LRC, DIN, SD);  // bit clock, word select, controller audio out, optional shutdown pin
  module.setFormat(22050, 16, 1);      // 22.05 kHz sample rate, 16-bit samples, mono output
  module.setDefaultTone(880, 9000);    // 880 Hz tone, amplitude 9000
  module.setEnabled(true);

  Serial.println("MAX98357 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  // The advanced example demonstrates both canned tones and raw sample output.
  module.playDefaultTone(300);         // play the stored tone for 300 ms
  module.playTone(440, 300, 6000);     // 440 Hz tone, 300 ms, amplitude 6000

  for (size_t i = 0; i < 96; ++i) {
    customWave[i] = (i % 24 < 12) ? 7000 : -7000;
  }
  module.writeSamples(customWave, 96);
  Serial.println(module.lastMessage());
}

void loop() {
}
