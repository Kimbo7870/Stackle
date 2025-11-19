#include "mainMenuState.h"
#include "optionsState.h"
#include "levelSelectorState.h"
#include "statsState.h"
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "core/level.h" 
#include <iostream>

mainMenuState::mainMenuState(StateMachine& sm) : 
    stateMachine(sm),
    playButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f - 80,
        400, 80, "PLAY", 40, [this] () {
            // On click, change to GameState (placeholder level data for now)
            // You would replace LevelData{} with actual level selection logic
            // stateMachine.changeState...
			//const Level level = Level::loadLevel(1);
            stateMachine.changeState(std::make_unique<levelSelectorState>(stateMachine));
        }
    ),
    scoreboardButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 20,
        400, 80, "SCOREBOARD", 40, [this] () {
            stateMachine.changeState(std::make_unique<statsState>(stateMachine));
        }
    ),
    optionsButton(  // <-- Add this button
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 120,
        400, 80, "SETTINGS", 40, [this] () {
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
    subtitleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 100 }, "THE BLOCK GAME", 60, WHITE, app::ui::TextAlignment::CENTER),
    scoreLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 160 }, "Score: 0", 36, WHITE, app::ui::TextAlignment::CENTER)
{

}

void mainMenuState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);
    {   PlayerData p; p.load(); scoreLabel.setText("Score: " + std::to_string(p.getTotalScore())); }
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
    scoreLabel.render(titleFont); 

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
