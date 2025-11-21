/*
 * levelSelectorState.h
 *
 *  Author:
 *
 *      State for selecting which level to play. 
 *      Displays a grid of level buttons with unlock status, star ratings, and theme icons. 
 *      Allows navigation to selected levels or back to the main menu.
 */



// src/app/states/levelSelectorState.h
#pragma once
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Icon.h"
#include "app/ui/components/Snow.h"
#include "core/playerData.h"
#include <vector>
#include <string>
#include "raylib.h"

class levelSelectorState : public IState {
public:
    explicit levelSelectorState(StateMachine& sm);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;
    PlayerData playerData;

    std::vector<app::ui::Button> levelButtons;

    app::ui::Button backButton;
    app::ui::Icon   backIcon;
    app::ui::Icon   starIcon;
    app::ui::Icon   themeIcon;

    app::ui::Label selectLabel;

    Font titleFont{};
    std::string _themeIconCache;

    Snow _snow;
    bool _snowInit = false;

    void setButtonLabel(app::ui::Button& button, int buttonNumber);
    void greyButton(app::ui::Button& button);
    void drawStars(const Rectangle& btnRect, int count);
};
