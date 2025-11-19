/*
 * Sound.cpp
 *
 *  Author:
 *
 *      Implementation of sound playback with volume settings.
 */

#include "Sound.h"
#include "raylib.h"
#include "app/states/optionsState.h"

void playSound(const char* soundFile) {
	const Sound sound = LoadSound(soundFile);
	SetSoundVolume(sound, optionsState::sfxVolume);
	PlaySound(sound);
}