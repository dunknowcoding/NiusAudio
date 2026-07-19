// PT8211 advanced example.
//
// This sketch changes the sample rate and plays two short tones.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;  // Module label: BCK
static const int WS = 13;    // Module label: WS
static const int DIN = 11;   // Module label: DIN, controller audio out

NiusAudioPt8211Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN);            // bit clock, word select, data in
  module.setFormat(44100, 16, 2);           // 44.1 kHz sample rate, 16-bit samples, 2 channels
  module.setDefaultTone(523, 9000);         // 523 Hz tone with moderate amplitude

  Serial.println("PT8211 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(250);              // play the stored tone for 250 ms
  module.playTone(784, 250, 7000);          // play a second tone with a different pitch and amplitude
  Serial.println(module.lastMessage());
}

void loop() {
}
