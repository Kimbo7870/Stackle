#include "optionsState.h"
#include <iostream>

// I (jan) will be finishing this implementation
// For now, this is a basic options menu with volume control and a back button

float optionsState::musicVolume = 1.0f;

optionsState::optionsState(StateMachine& sm) : 
    stateMachine(sm),
    titleLabel(
        { GetScreenWidth() / 2.0f, 150.0f }, 
        "SETTINGS", 
        80, 
        WHITE, 
        app::ui::TextAlignment::CENTER
    ),
    volumeValueLabel(
        { GetScreenWidth() / 2.0f + 270.0f, GetScreenHeight() - 320.0f },  // Same Y as slider center
        "",
        20,
        WHITE,
        app::ui::TextAlignment::CENTER
    ),
    volumeSlider(
        (GetScreenWidth() - 420) / 2.0f,
        GetScreenHeight() - 340.0f,
        420.0f, 40.0f,
        0.0f, 1.0f, musicVolume,
        [this](float value) {
            //SetMasterVolume(value);
            // music volume is now changed in app.cpp while loop!
            musicVolume = value;
            volumeValueLabel.setText(volumeSlider.getValueText());
        }
    ),
    backButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 220,
        400, 80, "BACK", 40, 
        [this]() {
            stateMachine.popState();
        }
    ),
    musicIcon()
{
    // we need to do this here everytime the optionsState is initialized
    // since the volumeSlider callback only triggers on value change
    // and we want to show the current volume when opening the options menu
    volumeValueLabel.setText(volumeSlider.getValueText());
    _musicIconX = (GetScreenWidth() - 420) / 2.0f - 40.0f;
    _musicIconY = GetScreenHeight() - 320.0f;
}

void optionsState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);
    musicIcon.load("src/resources/icons/volume.png");
    musicIcon.setSize(40.0f);
}

void optionsState::handleInput() {
    backButton.update();
    volumeSlider.update();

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

    volumeValueLabel.render(font);
    volumeSlider.render();

    musicIcon.render(_musicIconX, _musicIconY, WHITE);
}

void optionsState::onExit() {
    UnloadFont(font);
}