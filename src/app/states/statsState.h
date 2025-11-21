/*
 * statsState.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Displays player statistics: name, best score, level progress, currency, and level stars
 */

#pragma once
#include "app/stateMachine.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Button.h"
#include "raylib.h"
#include "core/playerData.h"
#include "app/ui/components/Snow.h"

#include "app/ui/components/Icon.h"
#include "core/theme.h"

class statsState : public IState {
public:
    statsState(StateMachine& sm);

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
    
    // UI Components
    Font titleFont;
    Font statsFont;
    app::ui::Label titleLabel;
    app::ui::Button backButton;

    app::ui::Icon star0Icon;
    app::ui::Icon star1Icon;
    app::ui::Icon star2Icon;
    app::ui::Icon star3Icon;
    app::ui::Icon starLockIcon;

    app::ui::Icon currencyIcon;
    app::ui::Label scoreLabel;
    
    // Player data (would ideally be passed from global game state)
    PlayerData playerStats;

    Snow _snow;
    bool _snowInit = false;

private:
    void drawLevelStarsGrid(const Theme& th);
    const app::ui::Icon& pickStarIconForLevel(int levelNumber) const;
};