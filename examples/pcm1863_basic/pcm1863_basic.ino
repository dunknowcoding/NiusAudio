// PCM1863 basic example.
//
// This sketch only brings up the control side and reports whether the ADC answered on I2C.

#include <NiusAudio.h>

static const int I2C_SDA = 8;    // Module label: SDA
static const int I2C_SCL = 9;    // Module label: SCL
static const int ADDRESS = 0x4A; // Common PCM186x family address on many boards
static const int PDN = -1;       // Optional power-down pin not connected
static const int MCLK = 10;      // Module label: MCLK
static const int BCLK = 14;      // Module label: BCK
static const int WS = 13;        // Module label: LRCK
static const int DOUT = 12;      // Module label: DOUT, ADC to controller

NiusAudioPcm1863Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS, PDN);
  module.setAudioPins(MCLK, BCLK, WS, DOUT);
  module.setFormat(16000, 16, 2);

  Serial.println("PCM1863 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  Serial.print("Codec ready: ");
  Serial.println(module.codecControlReady() ? "yes" : "no");
}

void loop() {
}
