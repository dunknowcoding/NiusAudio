// PCM5102 advanced example.
//
// This sketch shows custom pins, a higher sample rate, tone helpers,
// and raw waveform output.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;     // Module label: BCK
static const int WS = 13;       // Module label: LCK or LRCK
static const int DIN = 11;      // Module label: DIN
static const int MCLK = 10;     // Module label: SCK when external MCLK is used

NiusAudioPcm5102Board module;
int16_t waveform[128];

void setup() {
  Serial.begin(115200);
  delay(2000);

  // Use explicit pins so the advanced sketch doubles as a wiring template.
  module.setPins(BCLK, WS, DIN, MCLK);  // bit clock, word select, controller audio out, optional master clock
  module.setFormat(44100, 16, 2);       // 44.1 kHz sample rate, 16-bit samples, 2 channels
  module.setDefaultTone(523, 8000);     // 523 Hz tone, amplitude 8000

  Serial.println("PCM5102 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(300);          // play the stored tone for 300 ms
  module.playTone(784, 300, 6000);      // 784 Hz tone, 300 ms, amplitude 6000

  for (size_t i = 0; i < 128; ++i) {
    waveform[i] = static_cast<int16_t>((static_cast<int32_t>(i) - 64) * 120);
  }
  module.writeSamples(waveform, 128);
  Serial.println(module.lastMessage());
}

void loop() {
}
