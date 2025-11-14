#include "mainMenuState.h"
#include "../stateMachine.h"
#include "../ui/components/Button.h"
#include <iostream>
#include "../ui/components/Sound.h"

#include "core/level.h" 
#include "gameState.h"

mainMenuState::mainMenuState(StateMachine& sm) : 
    stateMachine(sm),
    playButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f - 80,
        400, 80, "PLAY", 40, [this] () {
            std::cout << "Play button" << std::endl;
            // On click, change to GameState (placeholder level data for now)
            // You would replace LevelData{} with actual level selection logic
            // stateMachine.changeState...
            LevelData level = LevelLoader::fromFile("src/levels/exampleLevel.json");
            stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 1));
        }
    ),
    scoreboardButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 20,
        400, 80, "SCOREBOARD", 40, [&] () {
			//just to demo playSound
			playSound("src/resources/music/hitmarker.mp3");
		}
    ),
    optionsButton(  // <-- Add this button
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 120,
        400, 80, "OPTIONS", 40, [this] () {
            stateMachine.pushState(std::make_unique<optionsState>(stateMachine));
        }
    ),
    quitButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 220,
        400, 80, "QUIT", 40, [this] () {
            stateMachine.popState();
        }
    ),
    titleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f }, "STACKLE", 160, WHITE, app::ui::TextAlignment::CENTER),
    subtitleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 100 }, "THE BLOCK GAME", 60, WHITE, app::ui::TextAlignment::CENTER)
{

}

void mainMenuState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);
}

void mainMenuState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to levelSelectState, etc.
    playButton.update();
    scoreboardButton.update();
    optionsButton.update();
    quitButton.update();
}

void mainMenuState::update(float dt) {
    // Update menu logic: Animate buttons, check for hover effects, etc.
    // dt is delta time for frame-rate independent updates.
}

void mainMenuState::render() {
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);

    titleLabel.render(titleFont);
    subtitleLabel.render(titleFont);

    playButton.render(titleFont);
    scoreboardButton.render(titleFont);
    optionsButton.render(titleFont);
    quitButton.render(titleFont);
}

void mainMenuState::onExit() {
    // Cleanup: Free resources, save state if needed.
    // Don't unload the default font if our custom one failed to load
    UnloadFont(titleFont);
}
