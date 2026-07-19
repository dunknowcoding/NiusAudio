#include "NiusAudio.h"

#include "core/NiusAudioBackend.h"

const char *NiusAudio::libraryVersion() {
    return "0.3.1";
}

const char *NiusAudio::platformName() {
    return NiusAudioBackend::platformName();
}

const char *NiusAudio::backendStatus() {
    return NiusAudioBackend::backendStatus();
}

bool NiusAudio::supportsPlayback() {
    return NiusAudioBackend::supportsPlayback();
}

bool NiusAudio::supportsRecording() {
    return NiusAudioBackend::supportsRecording();
}

bool NiusAudio::supportsCodecControl() {
    return NiusAudioBackend::supportsCodecControl();
}
