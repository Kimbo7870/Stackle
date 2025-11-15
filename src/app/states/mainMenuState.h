/*
 * mainMenuState.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Menu that opens on game launch, contains exit button, level select button, stats button and options button. Displays title
 */

#pragma once
#include "raylib.h"
#include "../stateMachine.h"
#include "../ui/components/Button.h"
#include "../ui/components/Label.h"
#include "levelCompletedState.h"
#include "optionsState.h"

class mainMenuState : public IState {
public:
    mainMenuState(StateMachine& sm);

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;

    app::ui::Label titleLabel;
    app::ui::Label subtitleLabel;

    app::ui::Button playButton;
    app::ui::Button scoreboardButton;
    app::ui::Button quitButton;

    app::ui::Button optionsButton;

    Font titleFont;
};
