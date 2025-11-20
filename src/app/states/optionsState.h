/*
 * optionsState.h
 *
 *  Author: Jan Schweikert
 *
 *      Settings and options state. Provides controls for:
 *          - Music and sound effect volume sliders
 *          - Player name input
 *          - Theme selection and other preferences
 */

#pragma once
#include "raylib.h"
#include "app/stateMachine.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Slider.h"
#include "app/ui/components/Icon.h"
#include "app/ui/components/Snow.h"

class optionsState : public IState {
public:
    optionsState(StateMachine& sm);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

    // used to control music and sound effect volumes separately
    static float musicVolume;
    static float sfxVolume;
    static std::string playerName;
private:
    StateMachine& stateMachine;
    Font font;
    app::ui::Label titleLabel;
    app::ui::Label volumeValueLabel;
    app::ui::Label sfxValueLabel;
    app::ui::Button backButton;
    app::ui::Slider volumeSlider;
    app::ui::Slider sfxSlider;
    app::ui::Icon musicIcon;
    app::ui::Icon sfxIcon;

    Snow _snow;
    bool _snowInit = false;

    float _musicIconX;
    float _musicIconY;

    float _sfxIconX;
    float _sfxIconY;

    app::ui::Label nameLabel;
    Rectangle nameInputBox;
    bool nameInputActive;
    int letterCount;
    static constexpr int MAX_NAME_LENGTH = 20;

};
