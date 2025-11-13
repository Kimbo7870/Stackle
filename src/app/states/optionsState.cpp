#include "optionsState.h"
#include <iostream>

optionsState::optionsState(StateMachine& sm) : 
    stateMachine(sm),
    titleLabel(
        { GetScreenWidth() / 2.0f, 150.0f }, 
        "OPTIONS", 
        80, 
        WHITE, 
        app::ui::TextAlignment::CENTER
    ),
    backButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 220,
        400, 80, "BACK", 40, 
        [this]() {
            stateMachine.popState();
        }
    )
{
    // Constructor body is empty, initialization is done above
}

void optionsState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);
}

void optionsState::handleInput() {
    backButton.update();

    // You can still keep the ESC key as a shortcut
    if (IsKeyPressed(KEY_ESCAPE)) {
        stateMachine.popState();
    }
}

void optionsState::update(float dt) {
    // Update any animated UI elements here
}

void optionsState::render() {
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);

    titleLabel.render(font);
    backButton.render(font);
}

void optionsState::onExit() {
    UnloadFont(font);
}