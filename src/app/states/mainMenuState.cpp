#include "mainMenuState.h"
/*
 * mainMenuState.cpp
 *
 *  Author:
 *
 *      Implementation of the main menu state. 
 *          -Presents the player with navigation options, applies the current theme, and manages background effects.
 */

#include "optionsState.h"
#include "levelSelectorState.h"
#include "statsState.h"
#include "themeStoreState.h"
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "core/playerData.h"
#include "app/ui/components/ThemeManager.h" 
#include "app/audio/Sound.h"
#include "core/theme.h"
#include "core/level.h" 
#include <iostream>

static inline void applyButtonTheme(app::ui::Button& b, const Theme& th){
    b.setBackgroundColor(th.buttonBg); b.setHoverColor(th.buttonHover); b.setPressedColor(th.buttonPressed);
}

static inline void applyClassicMenuButton(app::ui::Button& b){
    b.setBackgroundColor({255,255,255, 33});   // translucent white (idle)
    b.setHoverColor     ({255,255,255,150});   // brighter on hover
    b.setPressedColor   ({200,200,200,180});   // grey-ish press
}

static Shader g_mistShader{};                                                     

static int g_mist_uTime = -1, g_mist_uRes = -1, g_mist_uAlpha = -1, g_mist_uTint = -1; 
static bool g_mistOn = false;                                                     
static float g_mistTime = 0.0f;                                                   
static float g_mistAlpha = 0.5f;  

static inline void LoadHalloweenMistIfNeeded(){                                   
    if (g_mistOn) return;                                                         
    g_mistShader = LoadShader(0, "src/resources/shaders/mist.fs");                
    g_mist_uTime  = GetShaderLocation(g_mistShader, "uTime");                     
    g_mist_uRes   = GetShaderLocation(g_mistShader, "uResolution");               
    g_mist_uAlpha = GetShaderLocation(g_mistShader, "uAlpha");                    
    g_mist_uTint  = GetShaderLocation(g_mistShader, "uTint");                     
    float res[2] = { (float)GetRenderWidth(), (float)GetRenderHeight() };         
    SetShaderValue(g_mistShader, g_mist_uRes, res, SHADER_UNIFORM_VEC2);          
    SetShaderValue(g_mistShader, g_mist_uAlpha, &g_mistAlpha, SHADER_UNIFORM_FLOAT); 
    float tint[3] = { 0.95f, 0.90f, 0.80f };                                      
    SetShaderValue(g_mistShader, g_mist_uTint, tint, SHADER_UNIFORM_VEC3);        
    g_mistTime = 0.0f;                                                            
    g_mistOn = true;                                                              
}                                                                                 

static inline void UnloadHalloweenMist(){                                         
    if (!g_mistOn) return;                                                        
    UnloadShader(g_mistShader);                                                   
    g_mistOn = false;                                                             
}                                                                                 


// Apply theme palette to menu UI
void mainMenuState::applyThemePalette(const Theme& th){
    if (th.id == "classic") {
        applyClassicMenuButton(themesButton);
        applyClassicMenuButton(playButton);
        applyClassicMenuButton(scoreboardButton);
        applyClassicMenuButton(optionsButton);
        applyClassicMenuButton(quitButton);

        titleLabel.setColor(WHITE);
        subtitleLabel.setColor(WHITE);
        scoreLabel.setColor(WHITE);

        // classic button text stays white
        themesButton.setTextColor(WHITE);
        playButton.setTextColor(WHITE);
        scoreboardButton.setTextColor(WHITE);
        optionsButton.setTextColor(WHITE);
        quitButton.setTextColor(WHITE);
    } else {
        auto apply=[&](app::ui::Button& b){
            b.setBackgroundColor(th.buttonBg);
            b.setHoverColor     (th.buttonHover);
            b.setPressedColor   (th.buttonPressed);
        };
        apply(themesButton);
        apply(playButton);
        apply(scoreboardButton);
        apply(optionsButton);
        apply(quitButton);

        titleLabel.setColor(th.textPrimary);
        subtitleLabel.setColor(th.textPrimary);
        scoreLabel.setColor(th.textPrimary);

        // menu button text color from theme
        Color menuTxt = th.menuButtonText;   // pulled from Theme
        themesButton.setTextColor(menuTxt);
        playButton.setTextColor(menuTxt);
        scoreboardButton.setTextColor(menuTxt);
        optionsButton.setTextColor(menuTxt);
        quitButton.setTextColor(menuTxt);
    }
} 

mainMenuState::mainMenuState(StateMachine& sm) : 
    stateMachine(sm),

    // Themes button added above Play
    themesButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 120,
        400, 80, "STORE", 40, [this](){
            stateMachine.pushState(std::make_unique<themeStoreState>(stateMachine));
        }
    ),

    playButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f - 180,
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
        GetScreenHeight() / 2.0f - 80,
        400, 80, "SCOREBOARD", 40, [this] () {
            stateMachine.changeState(std::make_unique<statsState>(stateMachine));
        }
    ),
    optionsButton(  // <-- Add this button
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 20,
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
    scoreLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 160 }, "Money: 0", 36, WHITE, app::ui::TextAlignment::CENTER)
{
    // Init theme-related caches for menu
    _themeIdCache.clear();
    _pointsCache = -1;
}

void mainMenuState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.

    // Apply theme, score label, and menu music
    {
        PlayerData pd; pd.load();
        ThemeManager::setSelected(pd.getSelectedTheme());
        const Theme& th = ThemeManager::current();

        titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);

        _pointsCache = pd.getTotalScore();
        scoreLabel.setText("Money: " + std::to_string(_pointsCache));

        if (!th.musicPath.empty()) playSound(th.musicPath.c_str());
        else                        playSound("src/resources/music/menu.ogg");

        applyThemePalette(th);

        // Snow effect setup reset per-entry
        _snowInit = false;
        if (th.effect == ThemeEffect::Snow && !_snowInit) { _snow.init(180); _snowInit = true; }
        _themeIdCache = th.id;

        // Halloween mist toggle on enter
        if (th.id == "halloween") LoadHalloweenMistIfNeeded();
        else UnloadHalloweenMist(); 
    }
}

void mainMenuState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to levelSelectState, etc.
    themesButton.update();
    playButton.update();
    scoreboardButton.update();
    optionsButton.update();
    quitButton.update();
}

void mainMenuState::update(float dt) {
    // Update menu logic: Animate buttons, check for hover effects, etc.
    // dt is delta time for frame-rate independent updates.

    // Live-refresh score and theme when player data changes
    PlayerData pd; pd.load();
        if (pd.getTotalScore() != _pointsCache) {
            _pointsCache = pd.getTotalScore();
            scoreLabel.setText("Money: " + std::to_string(_pointsCache));
        }
        if (pd.getSelectedTheme() != _themeIdCache) {
            ThemeManager::setSelected(pd.getSelectedTheme());
            const Theme& th = ThemeManager::current();
            applyThemePalette(th);

            if (th.effect == ThemeEffect::Snow) {
                if (!_snowInit) { _snow.init(180); _snowInit = true; }
            } else {
                _snowInit = false;
            }
            _themeIdCache = th.id;

            // halloween shader
            if (th.id == "halloween") LoadHalloweenMistIfNeeded();                 
            else UnloadHalloweenMist();                       
        }

        if (ThemeManager::current().effect == ThemeEffect::Snow) { _snow.update(dt); }  

        if (g_mistOn) {                                                             
            g_mistTime += dt;                                                       
            SetShaderValue(g_mistShader, g_mist_uTime, &g_mistTime, SHADER_UNIFORM_FLOAT); 
        }                                                                           
}
void mainMenuState::render() {
    const Theme& th = ThemeManager::current();
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom);

    // Mist draws between background and UI (behind text/buttons)
    if (g_mistOn) {                                                             
        float res[2] = { (float)GetRenderWidth(), (float)GetRenderHeight() };   
        SetShaderValue(g_mistShader, g_mist_uRes, res, SHADER_UNIFORM_VEC2);    
        BeginShaderMode(g_mistShader);                                          
        DrawRectangle(0,0,GetRenderWidth(),GetRenderHeight(), WHITE);           
        EndShaderMode();                                                        
    }

    if (th.effect == ThemeEffect::Snow && _snowInit) { _snow.draw(); }

    titleLabel.render(titleFont);
    subtitleLabel.render(titleFont);
    scoreLabel.render(titleFont); 

    themesButton.render(titleFont);
    playButton.render(titleFont);
    scoreboardButton.render(titleFont);
    optionsButton.render(titleFont);
    quitButton.render(titleFont);
}

void mainMenuState::onExit() {
    // Cleanup: Free resources, save state if needed.
    // Don't unload the default font if our custom one failed to load
    UnloadFont(titleFont);
    UnloadHalloweenMist();
}
