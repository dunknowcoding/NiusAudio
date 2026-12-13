// MAX4466 basic example.
//
// This sketch reads a simple peak-to-peak level from the module's analog output.

#include <NiusAudio.h>

// Wiring used in this example.
static const int OUT = A0;       // Module label: OUT, analog output to the controller ADC pin
static const int powerPin = -1;       // Optional power control pin not connected
// Set this to the measured ADC reference. Keep the signal within ADC limits.
#if defined(ARDUINO_ARCH_STM32)
static const float adcReference = 3.3f;  // Typical Nucleo VDDA
#else
static const float adcReference = 5.0f;  // Classic 5 V Uno
#endif

NiusAudioMax4466Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(OUT, powerPin);          // analog output pin, optional power pin
  module.setReferenceVoltage(adcReference);  // ADC reference voltage

  Serial.println("MAX4466 basic");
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
