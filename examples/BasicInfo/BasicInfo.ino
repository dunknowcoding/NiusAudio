// BasicInfo validation example.
//
// This sketch exists to validate that the public NiusAudio surface compiles on
// a wide board matrix, even when a board family is only compile-safe today.

#include <NiusAudio.h>

volatile const char *gLibraryVersion = 0;
volatile const char *gPlatformName = 0;
volatile const char *gBackendStatus = 0;
volatile bool gSupportsPlayback = false;
volatile bool gSupportsRecording = false;
volatile bool gSupportsCodecControl = false;

void setup() {
  gLibraryVersion = NiusAudio::libraryVersion();
  gPlatformName = NiusAudio::platformName();
  gBackendStatus = NiusAudio::backendStatus();
  gSupportsPlayback = NiusAudio::supportsPlayback();
  gSupportsRecording = NiusAudio::supportsRecording();
  gSupportsCodecControl = NiusAudio::supportsCodecControl();
}

void loop() {
}