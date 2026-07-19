// UDA1334A basic example.
//
// This sketch starts the DAC path and plays one short default tone.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;       // Module label: BCK
static const int WS = 13;         // Module label: WS or LRCLK
static const int DIN = 11;        // Module label: DATA or DIN
static const int FMT0 = -1;       // Optional format pin not connected
static const int FMT1 = -1;       // Optional format pin not connected
static const int DEEM = -1;       // Optional de-emphasis pin not connected

NiusAudioUda1334aBoard module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN, FMT0, FMT1, DEEM); // bit clock, word select, controller audio out, format pins, de-emphasis pin
  module.setFormat(16000, 16, 2);                  // 16 kHz sample rate, 16-bit samples, 2 channels
  module.useI2sFormat();

  Serial.println("UDA1334A basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(500);                      // play the stored tone for 500 ms
  Serial.println(module.lastMessage());
}

void loop() {
}
