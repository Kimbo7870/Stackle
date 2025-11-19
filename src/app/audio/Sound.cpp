#include "Sound.h"
#include "raylib.h"
#include "app/states/optionsState.h"

void playSound(const char* soundFile) {
	const Sound sound = LoadSound(soundFile);
	SetSoundVolume(sound, optionsState::sfxVolume);
	PlaySound(sound);
}


static float g_musicVol = 0.8f;   ///////////////
static float g_sfxVol   = 0.8f;   ///////////////

void app::audio::setMusicVolume(float v){ g_musicVol = std::clamp(v,0.0f,1.0f); /* SetMusicVolume(activeMusic, g_musicVol); */ } ///////////////
void app::audio::setSfxVolume  (float v){ g_sfxVol   = std::clamp(v,0.0f,1.0f); }                                              ///////////////
float app::audio::getMusicVolume(){ return g_musicVol; } ///////////////
float app::audio::getSfxVolume  (){ return g_sfxVol;   } ///////////////
