/*
Header file for main level selector state including data produced
from the saved date files
*/

#pragma once
#include "app/stateMachine.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Button.h"
#include "core/playerData.h"
#include "app/ui/components/Icon.h"

class levelSelectorState : public IState {
public:
    levelSelectorState(StateMachine& sm);
    void greyButton(app::ui::Button& button);
    void drawStars(const Rectangle& btnRect, int count);
    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
	void setButtonLabel(app::ui::Button& button, const int buttonNumber);

    StateMachine& stateMachine;

    app::ui::Label selectLabel;

    app::ui::Button playButton1;
    app::ui::Button playButton2;
    app::ui::Button playButton3;

    app::ui::Button backButton;
    app::ui::Icon backIcon;
    app::ui::Icon starIcon;

    Font titleFont;

    PlayerData playerData;
};
