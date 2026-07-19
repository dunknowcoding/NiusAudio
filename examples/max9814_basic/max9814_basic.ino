// MAX9814 basic example.
//
// This sketch reads a simple peak-to-peak level from the module's analog output.

#include <NiusAudio.h>

// Wiring used in this example.
static const int OUT = A0;       // Module label: OUT, analog output to the controller ADC pin
static const int PWR = -1;       // Optional power control pin not connected
static const float VREF = 5.0f;  // ADC reference voltage used by this sketch

NiusAudioMax9814Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(OUT, PWR);          // analog output pin, optional power pin
  module.setReferenceVoltage(VREF);  // ADC reference voltage

  Serial.println("MAX9814 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  const uint16_t peakToPeak = module.capturePeakToPeak();
  Serial.print("Peak to peak: ");
  Serial.println(peakToPeak);
}

void loop() {
}
