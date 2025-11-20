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
#include "app/ui/components/Icon.h"

#include "app/ui/components/Snow.h"
#include "app/ui/components/ThemeManager.h"
#include <string>
#include "core/theme.h" 

struct Theme;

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
    
    app::ui::Icon optionsIcon;
    app::ui::Icon scoreboardIcon;
    app::ui::Icon themesIcon;
    app::ui::Icon quitIcon;

    app::ui::Icon currencyIcon;

    Font titleFont;

    Snow _snow;
    bool _snowInit = false;

    void applyThemePalette(const Theme& th);
    std::string _themeIdCache;
    int _pointsCache = -1;


    // mist
    Shader _mistShader{};   
    bool   _mistOn = false; 
    int    _mist_uTime = -1;
    int    _mist_uRes  = -1;
    int    _mist_uAlpha= -1;
    int    _mist_uTint = -1;
    float  _mistTime = 0.0f;
    float  _mistAlpha = 0.35f;
};
