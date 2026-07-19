#ifndef NIUS_AUDIO_H
#define NIUS_AUDIO_H

#include "core/NiusAudioTypes.h"
#include "modules/cs4344/NiusAudioCs4344.h"
#include "modules/cs5343/NiusAudioCs5343.h"
#include "modules/es7243e/NiusAudioEs7243e.h"
#include "modules/es9023/NiusAudioEs9023.h"
#include "modules/generic_i2s_input/NiusAudioGenericI2sInput.h"
#include "modules/generic_i2s_output/NiusAudioGenericI2sOutput.h"
#include "modules/ics43434/NiusAudioIcs43434.h"
#include "modules/inmp441/NiusAudioInmp441.h"
#include "modules/bk3266/NiusAudioBk3266.h"
#include "modules/jdy_64/NiusAudioJdy64.h"
#include "modules/kcx_bt_emitter/NiusAudioKcxBtEmitter.h"
#include "modules/lm386/NiusAudioLm386.h"
#include "modules/max4466/NiusAudioMax4466.h"
#include "modules/max98357/NiusAudioMax98357.h"
#include "modules/max98306/NiusAudioMax98306.h"
#include "modules/max9814/NiusAudioMax9814.h"
#include "modules/msm261s4030h0/NiusAudioMsm261s4030h0.h"
#include "modules/mh_m18/NiusAudioMhM18.h"
#include "modules/pam8403/NiusAudioPam8403.h"
#include "modules/pcm1863/NiusAudioPcm1863.h"
#include "modules/pcm1808/NiusAudioPcm1808.h"
#include "modules/pcm5102/NiusAudioPcm5102.h"
#include "modules/pcm5122/NiusAudioPcm5122.h"
#include "modules/pt8211/NiusAudioPt8211.h"
#include "modules/sph0645/NiusAudioSph0645.h"
#include "modules/tpa3116d2/NiusAudioTpa3116d2.h"
#include "modules/uda1334a/NiusAudioUda1334a.h"
#include "modules/weact_es8311_ns4150b/NiusAudioWeActEs8311.h"
#include "modules/wm8960/NiusAudioWm8960.h"

// Top-level helper for simple capability checks before a sketch selects a
// specific module driver.
class NiusAudio {
public:
    // Library semantic version string.
    static const char *libraryVersion();

    // Human-friendly platform name chosen by the active backend.
    static const char *platformName();

    // Short backend summary that tells the user what is implemented.
    static const char *backendStatus();

    // Returns true when the current backend can send audio samples.
    static bool supportsPlayback();

    // Returns true when the current backend can capture audio samples.
    static bool supportsRecording();

    // Returns true when codec or module control over I2C or GPIO is available.
    static bool supportsCodecControl();
};

#endif
