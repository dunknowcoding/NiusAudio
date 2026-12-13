// MH-M18 basic example.
//
// This sketch shows the simplest button-style control path: one play-pause pulse.

#include <NiusAudio.h>

// Wiring used in this example.
static const int PLAY_PAUSE = 2;  // Module control pin: play/pause button input
static const int NEXT = 3;        // Module control pin: next-track button input
static const int PREVIOUS = 4;    // Module control pin: previous-track button input
static const int VOL_UP = 5;      // Module control pin: volume-up button input
static const int VOL_DOWN = 6;    // Module control pin: volume-down button input
static const int powerPin = -1;        // Optional module power control pin not connected

NiusAudioMhM18Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(PLAY_PAUSE, NEXT, PREVIOUS, VOL_UP, VOL_DOWN, powerPin); // play/pause, next, previous, volume up, volume down, power pin

  Serial.println("MH-M18 basic");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playPause();
  Serial.println(module.lastMessage());
}

void loop() {
}
