// MAX9814 advanced example.
//
// This sketch shows gain mode, attack-release mode, center calibration,
// and both peak and average analog level helpers.

#include <NiusAudio.h>

// Wiring used in this example.
static const int OUT = A0;        // Module label: OUT, analog output to the controller ADC pin
static const int PWR = -1;        // Optional power control pin not connected
static const int GAIN = -1;       // Optional gain strap pin not connected
static const int AR = -1;         // Optional attack-release strap pin not connected
static const int ENABLE = -1;     // Optional enable pin not connected
static const float VREF = 5.0f;   // ADC reference voltage used by this sketch

NiusAudioMax9814Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(OUT, PWR);                                          // analog output pin, optional power pin
  module.setControlPins(GAIN, AR, ENABLE);                           // gain pin, attack-release pin, enable pin
  module.setReferenceVoltage(VREF);                                  // ADC reference voltage
  module.setGainMode(NiusAudioMax9814Board::Gain60dB);               // use the highest default gain mode
  module.setAttackReleaseMode(NiusAudioMax9814Board::AttackRelease1To2000); // balanced AGC response
  module.setSampleWindowMs(50);                                      // 50 ms peak-to-peak window

  Serial.println("MAX9814 advanced");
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
