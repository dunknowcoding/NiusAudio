// WeAct ES8311 advanced example.
//
// This sketch shows how to override pins, set codec gain and volume,
// and verify both playback and capture with one play-and-capture call.

#include <NiusAudio.h>

// Wiring used in this example.
static const int SD = 3;        // Module label: SD
static const int I2C_SDA = 8;   // Module label: SDA
static const int I2C_SCL = 9;   // Module label: SCL
static const int MCLK = -1;     // Use the ES8311 BCLK-derived clock route
static const int BCLK = 14;     // Module label: BCK
static const int DOUT = 12;     // Module label: DO, codec to controller
static const int WS = 13;       // Module label: WS
static const int DIN = 11;      // Module label: DI, controller to codec

NiusAudioWeActEs8311Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  // Override every pin explicitly so the user can see the full setup surface.
  module.setControlPins(SD, I2C_SDA, I2C_SCL, MCLK); // shutdown, I2C, optional controller MCLK
  module.setAudioPins(BCLK, DOUT, WS, DIN);  // bit clock, codec data out, word select, codec data in
  module.setFormat(16000, 16, 1);            // 16 kHz sample rate, 16-bit samples, mono transport
  module.setCodecAddress(0x18);

  Serial.println("WeAct ES8311 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.setMuted(false);
  module.setOutputVolume(75);                // output volume in percent
  module.setMicrophoneGainLevel(6);          // codec gain step index

  if (!module.beginAudio()) {
    Serial.println(module.lastMessage());
    return;
  }

  uint16_t averageLevel = 0;
  uint16_t peakLevel = 0;
  // Play a tone, then measure both levels over the same microphone window.
  // This does not measure acoustic loopback.
  if (!module.playAndCaptureTone(660, 1000, 12000, &averageLevel, &peakLevel)) { // 660 Hz tone, 1000 ms, amplitude 12000
    Serial.println(module.lastMessage());
    return;
  }

  Serial.print("Average level: ");
  Serial.println(averageLevel);
  Serial.print("Peak level: ");
  Serial.println(peakLevel);
}

void loop() {
}
