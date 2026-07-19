// PCM1863 advanced example.
//
// This sketch adjusts the stored input-gain value, starts audio transport, and captures a short sample window.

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
int16_t samples[64];

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS, PDN);
  module.setAudioPins(MCLK, BCLK, WS, DOUT);
  module.setFormat(16000, 16, 2);
  module.setInputGainDb(12.0f);

  Serial.println("PCM1863 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }
  if (!module.beginAudio()) {
    Serial.println(module.lastMessage());
    return;
  }

  const size_t count = module.readSamples(samples, 64);
  Serial.print("Input gain dB: ");
  Serial.println(module.inputGainDb());
  Serial.print("Captured samples: ");
  Serial.println(count);
}

void loop() {
}
