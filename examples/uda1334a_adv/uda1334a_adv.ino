// UDA1334A advanced example.
//
// This sketch changes the serial format, enables de-emphasis,
// and demonstrates both tone helpers and raw waveform output.

#include <NiusAudio.h>

// Wiring used in this example.
static const int BCLK = 14;       // Module label: BCK
static const int WS = 13;         // Module label: WS or LRCLK
static const int DIN = 11;        // Module label: DATA or DIN
static const int FMT0 = -1;       // Optional format pin not connected
static const int FMT1 = -1;       // Optional format pin not connected
static const int DEEM = -1;       // Optional de-emphasis pin not connected

NiusAudioUda1334aBoard module;
int16_t waveform[128];

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setPins(BCLK, WS, DIN, FMT0, FMT1, DEEM); // bit clock, word select, controller audio out, format pins, de-emphasis pin
  module.setFormat(22050, 16, 2);                  // 22.05 kHz sample rate, 16-bit samples, 2 channels
  module.useLeftJustifiedFormat();
  module.setDeEmphasisEnabled(true);               // enable de-emphasis on supported boards
  module.setDefaultTone(880, 8000);                // 880 Hz tone, amplitude 8000

  Serial.println("UDA1334A advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playDefaultTone(300);                     // play the stored tone for 300 ms
  module.playTone(440, 300, 6000);                 // 440 Hz tone, 300 ms, amplitude 6000

  for (size_t i = 0; i < 128; ++i) {
    waveform[i] = (i % 32 < 16) ? 9000 : -9000;
  }
  module.writeSamples(waveform, 128);
  Serial.println(module.lastMessage());
}

void loop() {
}
