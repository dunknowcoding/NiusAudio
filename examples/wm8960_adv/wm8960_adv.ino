// WM8960 advanced example.
//
// This sketch demonstrates input-path selection, output-path selection,
// volume control, mute control, and codec loopback setup.

#include <NiusAudio.h>

// Wiring used in this example.
static const int I2C_SDA = 8;     // Module label: SDA
static const int I2C_SCL = 9;     // Module label: SCL
static const int ADDRESS = 0x1A;  // Default codec address on common boards
static const int MCLK = 10;       // Module label: MCLK
static const int BCLK = 14;       // Module label: BCLK
static const int WS = 13;         // Module label: LRC or LRCLK
static const int DOUT = 12;       // Module label: ADCDAT, codec to controller
static const int DIN = 11;        // Module label: DACDAT, controller to codec

NiusAudioWm8960Board module;

void setup() {
  Serial.begin(115200);
  delay(2000);

  module.setControlPins(I2C_SDA, I2C_SCL, ADDRESS);                // SDA pin, SCL pin, I2C address
  module.setAudioPins(MCLK, BCLK, WS, DOUT, DIN);                  // MCLK, bit clock, word select, codec data out, codec data in
  module.setFormat(16000, 16, 2);                                  // 16 kHz sample rate, 16-bit samples, 2 channels
  module.useInputPath(NiusAudioWm8960Board::InputMic1);            // use microphone input path 1
  module.setHeadphoneEnabled(true);                                // enable headphone output path
  module.setSpeakerEnabled(true);                                  // enable speaker output path

  Serial.println("WM8960 advanced");
  if (!module.begin()) {
    Serial.println(module.lastMessage());
    return;
  }
  module.setInputVolume(0x17);                                     // near 0 dB input PGA value
  module.setOutputVolume(0x79);                                    // 0 dB output value from codec scale
  module.setMuted(false);                                           // leave DAC output unmuted
  module.setLoopbackEnabled(true);                                  // route ADC path into DAC path inside the codec

  Serial.print("Codec ready: ");
  Serial.println(module.codecControlReady() ? "yes" : "no");
}

void loop() {
}
