// WM8960 basic example.
//
// This sketch only brings up the control side and reports whether the codec
// answered on I2C.

#include <NiusAudio.h>

// Wiring used in this example.
static const int I2C_SDA = 8;     // Module label: SDA
static const int I2C_SCL = 9;     // Module label: SCL
static const int ADDRESS = 0x1A;  // Default codec address on common boards
static const int MCLK = 10;       // Module label: MCLK
static const int BCLK = 14;       // Module label: BCLK
static const int WS = 13;         // Module label: LRC or LRCLK
static const int DOUT = 12;       // Module label: ADCDAT, codec to controller
static const int DIN = 11;        // Module label: DACDAT, controller to codec

NiusAudioWm8960Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS); // SDA pin, SCL pin, I2C address
  module.setAudioPins(MCLK, BCLK, WS, DOUT, DIN);   // MCLK, bit clock, word select, codec data out, codec data in
  module.setFormat(16000, 16, 2);                   // 16 kHz sample rate, 16-bit samples, 2 channels

  Serial.println("WM8960 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  Serial.print("Codec ready: ");
  Serial.println(module.codecControlReady() ? "yes" : "no");
}

void loop() {
}
