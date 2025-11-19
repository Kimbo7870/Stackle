#pragma once

void playSound(const char* soundFile);

namespace app { namespace audio {
    void setMusicVolume(float v);  // 0..1 ///////////////
    void setSfxVolume(float v);    // 0..1 ///////////////
    float getMusicVolume();        ///////////////
    float getSfxVolume();          ///////////////
} }