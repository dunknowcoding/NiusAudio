// ES7243E advanced example.
//
// This sketch changes microphone gain, starts audio transport,
// and captures a short sample window.

#include <NiusAudio.h>

// Wiring used in this example.
static const int I2C_SDA = 8;     // Module label: SDA
static const int I2C_SCL = 9;     // Module label: SCL
static const int ADDRESS = 0x10;  // Default address used by the current driver setup
static const int MCLK = 10;       // Module label: MCLK
static const int BCLK = 14;       // Module label: BCLK
static const int WS = 13;         // Module label: LRCK
static const int DOUT = 12;       // Module label: DOUT, ADC to controller

NiusAudioEs7243eBoard module;
int16_t samples[64];

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS); // SDA pin, SCL pin, I2C address
  module.setAudioPins(MCLK, BCLK, WS, DOUT);        // MCLK, bit clock, word select, ADC data out
  module.setFormat(16000, 16, 2);                   // 16 kHz sample rate, 16-bit samples, 2 channels
  module.setMicGainDb(30.0f);                       // 30 dB microphone gain

  Serial.println("ES7243E advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }
  if (!module.beginAudio()) {
    Serial.println(module.lastMessage());
    return;
  }

  const size_t count = module.readSamples(samples, 64);
  Serial.print("Mic gain dB: ");
  Serial.println(module.micGainDb());
  Serial.print("Captured samples: ");
  Serial.println(count);
}

void loop() {
}