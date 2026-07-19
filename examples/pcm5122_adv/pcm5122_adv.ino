// PCM5122 advanced example.
//
// This sketch enables I2C control mode, changes serial format settings,
// updates volume and mute state, and plays a custom tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int I2C_SDA = 8;    // Module label: SDA
static const int I2C_SCL = 9;    // Module label: SCL
static const int ADDRESS = 0x4C; // Common default I2C address for PCM51xx devices
static const int MODE1 = -1;     // Optional hardware mode pin not connected
static const int MODE2 = -1;     // Optional hardware mode pin not connected
static const int BCLK = 14;      // Module label: BCK
static const int WS = 13;        // Module label: LRCK or WSEL
static const int DIN = 11;       // Module label: DIN, controller audio out
static const int MCLK = -1;      // External master clock not used in this example

NiusAudioPcm5122Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS, MODE1, MODE2); // SDA pin, SCL pin, I2C address, optional mode pins
  module.setAudioPins(BCLK, WS, DIN, MCLK);                       // bit clock, word select, data in, optional master clock
  module.setFormat(44100, 16, 2);                                 // 44.1 kHz sample rate, 16-bit samples, 2 channels
  module.useI2cMode();                                            // enable register control over I2C
  module.useI2sFormat();                                          // select the common I2S serial format
  module.setDefaultTone(523, 8000);                               // 523 Hz tone, amplitude 8000
  module.setVolumeDb(-6.0f, -6.0f);                               // reduce both channels by 6 dB
  module.setAutoMuteEnabled(false);                               // keep playback active even on small silent gaps
  module.setDeEmphasisEnabled(false);                             // leave de-emphasis off for the common case
  module.setMuted(false);                                         // keep the DAC unmuted

  Serial.println("PCM5122 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }
  if (!module.beginAudio()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(300);                                    // play the stored tone for 300 ms
  module.playTone(784, 300, 6000);                                // 784 Hz tone, 300 ms, amplitude 6000
  Serial.println(module.lastMessage());
}

void loop() {
}