// MAX4466 advanced example.
//
// This sketch shows center calibration, peak detection, average level,
// and conversion from ADC reading to volts.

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
  module.setSampleWindowMs(50);      // 50 ms peak-to-peak window

  Serial.println("MAX4466 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.calibrateCenter(64);
  Serial.print("Center reading: ");
  Serial.println(module.centerReading());
  Serial.print("Average level: ");
  Serial.println(module.captureAverageLevel(128));
  Serial.print("Peak level: ");
  Serial.println(module.capturePeakLevel(128));
  Serial.print("Peak-to-peak volts: ");
  Serial.println(module.toVolts(module.capturePeakToPeak()));
}

void loop() {
}
