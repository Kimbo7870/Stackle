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
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Label.h"

#include "app/ui/components/Snow.h"
#include "app/ui/components/ThemeManager.h"            ///  // moved to non-components path
#include <string>                           ///

struct Theme;                               ///  // fwd-declare to use in method signature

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

    app::ui::Label scoreLabel;

    app::ui::Button themesButton; 

    app::ui::Button playButton;
    app::ui::Button scoreboardButton;
    app::ui::Button quitButton;

    app::ui::Button optionsButton;

    Font titleFont;

    Snow _snow;
    bool _snowInit = false;

    // NEW CODE //
    std::string _themeIdCache;              ///  // track current theme id
    int _pointsCache = -1;                  ///  // track current points for label refresh
    void applyThemePalette(const Theme& th);///  // centralize button/label styling
};
