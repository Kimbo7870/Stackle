/*
 * optionsState.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Opens pop up from pause menu, main menu, or level select that contains various options
 */

#ifndef SRC_APP_STATES_OPTIONSSTATE_H_
#define SRC_APP_STATES_OPTIONSSTATE_H_
#include "../stateMachine.h"
#include "../ui/components/Label.h"
#include "../ui/components/Button.h"
#include "../ui/components/Slider.h"
#include "../ui/components/Icon.h"
#include "raylib.h"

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
#endif