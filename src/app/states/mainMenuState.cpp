#include "mainMenuState.h"
#include "../stateMachine.h"
#include "../ui/components/Button.h"
#include "raylib.h"

mainMenuState::mainMenuState(StateMachine& sm) : stateMachine(sm) {
    // Constructor: Initialize the state machine reference.
}

void mainMenuState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.
}

void mainMenuState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to levelSelectState, etc.
}

void mainMenuState::update(float dt) {
    // Update menu logic: Animate buttons, check for hover effects, etc.
    // dt is delta time for frame-rate independent updates.
}

void mainMenuState::render() {
    // Render the menu: Draw title, buttons, background.
    // Example: Use your rendering API to draw elements.
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK); // Background
    Vector2 pos = { 20, 10 };
    DrawTextEx(GetFontDefault(), "Stackle", pos, 60.0f, 2.0f, WHITE); // Title

/*     app::ui::Button exitButton(50, 150, 200, 50, "Exit", [&]() {
        // Exit button action
        stateMachine.popState();
    });
    exitButton.update();
    exitButton.render();
    stateMachine.applyPendingChanges(); */
    
}

void mainMenuState::onExit() {
    // Cleanup: Free resources, save state if needed.
}