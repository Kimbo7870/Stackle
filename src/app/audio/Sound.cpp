#include "Sound.h"
#include "raylib.h"

void playSound(const char* soundFile) {
	const Sound sound = LoadSound(soundFile);
	PlaySound(sound);
}
