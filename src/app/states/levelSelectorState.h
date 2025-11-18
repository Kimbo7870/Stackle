/*
Header file for main level selector state including data produced
from the saved date files
*/

#pragma once

#include "../stateMachine.h"
#include "../ui/components/Label.h"
#include "../ui/components/Button.h"
#include "gameState.h"
#include "../../core/saveData.h"
#include "../../core/saveManager.h"

class levelSelectorState : public IState {
public:
    levelSelectorState(StateMachine& sm);
    void greyButton(app::ui::Button& button);
    void drawStars(int x, int y, int count);
    void onEnter();
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:

    StateMachine& stateMachine;

    app::ui::Label selectLabel;

    app::ui::Button playButton1;
    app::ui::Button playButton2;
    app::ui::Button playButton3;

    app::ui::Button backButton;

    Font titleFont;

    SaveData currentSave;
};
