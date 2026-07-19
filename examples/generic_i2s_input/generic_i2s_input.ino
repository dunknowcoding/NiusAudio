// Generic input for an I2S ADC or microphone whose operating mode is selected
// by hardware straps. Verify the module's voltage and pin labels first.

#include <NiusAudio.h>

NiusAudioGenericI2sInput audio;

void setup() {
  Serial.begin(115200);
  audio.setPins(14, 13, 12);  // BCLK, WS/LRCK, module DOUT
  audio.setFormat(16000, 16, 1);

  if (!audio.begin()) {
    Serial.println(audio.lastMessage());
    return;
  }
  Serial.print("Average: ");
  Serial.println(audio.captureAverageLevel(256));
  Serial.print("Peak: ");
  Serial.println(audio.capturePeakLevel(256));
}

void loop() {}
