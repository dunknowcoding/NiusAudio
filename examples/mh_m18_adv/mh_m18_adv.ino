// MH-M18 advanced example.
//
// This sketch demonstrates button-pulse timing and several media-control actions.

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
  module.setPulseMs(120);                                                    // button pulse width in milliseconds

  Serial.println("MH-M18 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }

  module.playPause();
  module.nextTrack();
  module.volumeUp();
  Serial.println(module.lastMessage());
}

void loop() {
}
