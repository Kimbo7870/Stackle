#include "mainMenuState.h"
#include "optionsState.h"
#include "levelSelectorState.h"
#include "statsState.h"
#include "themeStoreState.h"
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "core/playerData.h"
#include "app/ui/components/ThemeManager.h"            ///  // corrected include
#include "app/audio/Sound.h"                ///  // for playSound()
#include "core/theme.h"                     ///  // Theme definition
#include "core/level.h" 
#include <iostream>

static inline void applyButtonTheme(app::ui::Button& b, const Theme& th){ ///
    b.setBackgroundColor(th.buttonBg); b.setHoverColor(th.buttonHover); b.setPressedColor(th.buttonPressed); ///
} ///

static inline void applyClassicMenuButton(app::ui::Button& b){                   ///
    b.setBackgroundColor({255,255,255, 33});   /// translucent white (idle)
    b.setHoverColor     ({255,255,255,150});   /// brighter on hover
    b.setPressedColor   ({200,200,200,180});   /// grey-ish press
}       ///

// NEW CODE //
void mainMenuState::applyThemePalette(const Theme& th){                          ///
    if (th.id == "classic") {                                                    ///
        applyClassicMenuButton(themesButton);                                    ///
        applyClassicMenuButton(playButton);                                      ///
        applyClassicMenuButton(scoreboardButton);                                ///
        applyClassicMenuButton(optionsButton);                                   ///
        applyClassicMenuButton(quitButton);                                      ///
        titleLabel.setColor(WHITE);                                              ///
        subtitleLabel.setColor(WHITE);                                           ///
        scoreLabel.setColor(WHITE);                                              ///
    } else {                                                                     ///
        auto apply=[&](app::ui::Button& b){                                      ///
            b.setBackgroundColor(th.buttonBg);                                   ///
            b.setHoverColor     (th.buttonHover);                                ///
            b.setPressedColor   (th.buttonPressed);                              ///
        };                                                                       ///
        apply(themesButton);                                                     ///
        apply(playButton);                                                       ///
        apply(scoreboardButton);                                                 ///
        apply(optionsButton);                                                    ///
        apply(quitButton);                                                       ///
        titleLabel.setColor(th.textPrimary);                                     ///
        subtitleLabel.setColor(th.textPrimary);                                  ///
        scoreLabel.setColor(th.textPrimary);                                      ///
    }                                                                            ///
}                                                                                ///

mainMenuState::mainMenuState(StateMachine& sm) : 
    stateMachine(sm),

    // NEW CODE // THEMES button goes above PLAY
    themesButton(                                                      /// 
        (GetScreenWidth() - 400) / 2.0f,                               /// 
        GetScreenHeight() / 2.0f - 180,                                /// 
        400, 80, "THEMES", 40, [this](){                               /// 
            stateMachine.pushState(std::make_unique<themeStoreState>(stateMachine)); /// 
        }                                                              /// 
    ),                                                                 ///

    playButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f - 80,
        400, 80, "PLAY", 40, [this] () {
            // On click, change to GameState (placeholder level data for now)
            // You would replace LevelData{} with actual level selection logic
            // stateMachine.changeState...
			//const Level level = Level::loadLevel(1);
            stateMachine.changeState(std::make_unique<levelSelectorState>(stateMachine));
        }
    ),
    scoreboardButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 20,
        400, 80, "SCOREBOARD", 40, [this] () {
            stateMachine.changeState(std::make_unique<statsState>(stateMachine));
        }
    ),
    optionsButton(  // <-- Add this button
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 120,
        400, 80, "SETTINGS", 40, [this] () {
            stateMachine.pushState(std::make_unique<optionsState>(stateMachine));
        }
    ),
    quitButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 220,
        400, 80, "QUIT", 40, [this] () {
            stateMachine.popState();
        }
    ),
    titleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f }, "STACKLE", 160, WHITE, app::ui::TextAlignment::CENTER),
    subtitleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 100 }, "THE BLOCK GAME", 60, WHITE, app::ui::TextAlignment::CENTER),
    scoreLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 160 }, "Score: 0", 36, WHITE, app::ui::TextAlignment::CENTER)
{
    // NEW CODE //
    _themeIdCache.clear();                                                     ///
    _pointsCache = -1;                                                         ///
}

void mainMenuState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.

    // NEW CODE // apply theme, set score, play per-theme music                ///
    {                                                                          ///
        PlayerData pd; pd.load();                                              ///
        ThemeManager::setSelected(pd.getSelectedTheme());                      ///
        const Theme& th = ThemeManager::current();                             ///

        titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);

        _pointsCache = pd.getTotalScore();                                     ///
        scoreLabel.setText("Score: " + std::to_string(_pointsCache));          ///

        if (!th.musicPath.empty()) playSound(th.musicPath.c_str());            ///
        else                        playSound("src/resources/music/menu.ogg"); ///

        applyThemePalette(th);                                                 ///

        // Snow effect setup reset per-entry                                   ///
        _snowInit = false;                                                     ///
        if (th.effect == ThemeEffect::Snow && !_snowInit) { _snow.init(180); _snowInit = true; } ///
        _themeIdCache = th.id;                                                 ///
    }                                                                          ///
}

void mainMenuState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to levelSelectState, etc.
    themesButton.update();    ///  // NEW CODE
    playButton.update();
    scoreboardButton.update();
    optionsButton.update();
    quitButton.update();
}

void mainMenuState::update(float dt) {
    // Update menu logic: Animate buttons, check for hover effects, etc.
    // dt is delta time for frame-rate independent updates.

    // NEW CODE // live-refresh score + theme if something changed (e.g., store) ///
    PlayerData pd; pd.load();                                                   ///
    if (pd.getTotalScore() != _pointsCache) {                                   ///
        _pointsCache = pd.getTotalScore();                                      ///
        scoreLabel.setText("Score: " + std::to_string(_pointsCache));           ///
    }                                                                           ///
    if (pd.getSelectedTheme() != _themeIdCache) {                               ///
        ThemeManager::setSelected(pd.getSelectedTheme());                       ///
        const Theme& th = ThemeManager::current();                              ///
        applyThemePalette(th);                                                  ///
        // Handle snow effect toggle                                            ///
        if (th.effect == ThemeEffect::Snow) {                                   ///
            if (!_snowInit) { _snow.init(180); _snowInit = true; }              ///
        } else {                                                                 ///
            _snowInit = false;                                                  ///
        }                                                                        ///
        _themeIdCache = th.id;                                                  ///
    }                                                                           ///

    if (ThemeManager::current().effect == ThemeEffect::Snow) { _snow.update(dt); }  /// // keep snow ticking
}

void mainMenuState::render() {
    //EEE DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);
    // Keep original classic gradient; override only for non-classic themes.    ///
    const Theme& th = ThemeManager::current();              ///
    // if (th.id == "classic")                                 ///
    //     DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), DARKBLUE, SKYBLUE); ///
    // else                                                    ///
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom); ///

    titleLabel.render(titleFont);
    subtitleLabel.render(titleFont);
    scoreLabel.render(titleFont); 

    themesButton.render(titleFont);   /// // NEW CODE
    playButton.render(titleFont);
    scoreboardButton.render(titleFont);
    optionsButton.render(titleFont);
    quitButton.render(titleFont);

    if (th.effect == ThemeEffect::Snow && _snowInit) { _snow.draw(); }    /// // NEW CODE
}

void mainMenuState::onExit() {
    // Cleanup: Free resources, save state if needed.
    // Don't unload the default font if our custom one failed to load
    UnloadFont(titleFont);
}
