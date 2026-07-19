// Generic output for an I2S DAC or amplifier whose operating mode is selected
// by hardware straps. Verify the module's voltage and pin labels first.

#include <NiusAudio.h>

NiusAudioGenericI2sOutput audio;

void setup() {
  Serial.begin(115200);
  audio.setPins(14, 13, 11);  // BCLK, WS/LRCK, module DIN
  audio.setFormat(44100, 16, 2);

  if (!audio.begin()) {
    Serial.println(audio.lastMessage());
    return;
  }
  audio.playTone(440, 300);
  Serial.println(audio.lastMessage());
}

void loop() {}
