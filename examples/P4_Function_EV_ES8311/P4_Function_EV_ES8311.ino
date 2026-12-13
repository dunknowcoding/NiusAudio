// Espressif ESP32-P4-Function-EV-Board v1.5.2 with onboard ES8311.
// These are PCB nets, not default pins for an external WeAct breakout.
// Compare with esp-bsp/bsp/esp32_p4_function_ev_board/include/bsp/esp32_p4_function_ev_board.h.
#include <NiusAudio.h>
#if !defined(CONFIG_IDF_TARGET_ESP32P4)
#error "Select an ESP32-P4 target and verify the Function EV board revision."
#endif

NiusAudioWeActEs8311Board audio;
void setup() {
  Serial.begin(115200);
  audio.setControlPins(53, 7, 8, 13);  // PA enable, SDA, SCL, MCLK
  audio.setAudioPins(12, 11, 10, 9);   // BCLK, codec DO, WS, codec DI
  audio.setFormat(16000, 16, 1);
  if (!audio.begin() || !audio.beginAudio()) {
    Serial.println(audio.lastMessage());
    return;
  }
  Serial.println("Send t to request a 250 ms test tone.");
}
void loop() {
  if (Serial.read() == 't') audio.playTone(660, 250);
  delay(10);
}
