#include "Sound.h"
#include "app/states/optionsState.h"
#include "raylib.h"

void playSound(const char* soundFile) {
	const Sound sound = LoadSound(soundFile);
	SetSoundVolume(sound, optionsState::musicVolume);
	PlaySound(sound);
}
