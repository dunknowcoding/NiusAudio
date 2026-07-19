// MAX98357 basic example.
//
// This sketch starts the output path and plays the stored default tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;      // Module label: BCLK
static const int LRC = 13;       // Module label: LRC or LRCLK
static const int DIN = 11;       // Module label: DIN
static const int SD = -1;        // Optional shutdown pin not connected

NiusAudioMax98357Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  // Every pin is spelled out so the user can wire the board without another doc.
  module.setPins(BCLK, LRC, DIN, SD); // bit clock, word select, controller audio out, optional shutdown pin
  module.setFormat(16000, 16, 1);     // 16 kHz sample rate, 16-bit samples, mono output

  Serial.println("MAX98357 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  // Play one short default tone for a quick wiring check.
  module.playDefaultTone(500);         // play the stored tone for 500 ms
  Serial.println(module.lastMessage());
}

void loop() {
}
