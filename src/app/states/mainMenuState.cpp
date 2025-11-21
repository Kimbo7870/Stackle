#include "mainMenuState.h"
/*
 * mainMenuState.cpp
 *
 *  Author: Jan Schweikert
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
#include "core/theme.h"
#include <vector>
#include <cstdio>

static int buttonOffsetY = 60;
 
static inline void applyButtonTheme(app::ui::Button& b, const Theme& th){
    b.setBackgroundColor(th.buttonBg); b.setHoverColor(th.buttonHover); b.setPressedColor(th.buttonPressed);
}

static inline void applyClassicMenuButton(app::ui::Button& b){
    b.setBackgroundColor({255,255,255, 33});   // translucent white (idle)
    b.setHoverColor     ({255,255,255,150});   // brighter on hover
    b.setPressedColor   ({200,200,200,180});   // grey-ish press
}

// MC bg helpers
static std::vector<Texture2D> g_mcFrames{};
static bool  g_mcLoaded   = false;
static int   g_mcFrameIdx = 0;
static float g_mcTimer    = 0.0f;
static float g_mcFPS = 24.0f;

static inline void LoadMinecraftBgIfNeeded() {
    if (g_mcLoaded) return;
    g_mcFrames.clear();
    for (int i = 1; ; ++i) {
        char path[256];
        std::snprintf(path, sizeof(path),
                      "src/resources/images/minecraft_bg_4.4MB/frame_%03d.jpg", i);

        if (!FileExists(path)) break;

        Texture2D t = LoadTexture(path);
        SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);
        g_mcFrames.push_back(t);
    }

    g_mcLoaded   = !g_mcFrames.empty();
    g_mcFrameIdx = 0;
    g_mcTimer    = 0.0f;
}

static inline void UnloadMinecraftBg() {
    if (!g_mcLoaded) return;

    for (auto &t : g_mcFrames) UnloadTexture(t);
    g_mcFrames.clear();

    g_mcLoaded = false;
}



static Shader g_mistShader{};                                                     

static int g_mist_uTime = -1, g_mist_uRes = -1, g_mist_uAlpha = -1, g_mist_uTint = -1; 
static bool g_mistOn = false;                                                     
static float g_mistTime = 0.0f;                                                   
static float g_mistAlpha = 0.5f;  

static Texture2D g_halloweenBg{}; 
static bool g_halloweenBgLoaded = false; 
static inline void LoadHalloweenBgIfNeeded(){ 
    if (g_halloweenBgLoaded) return; 
    if (FileExists("src/resources/images/graveyard.png")) { 
        g_halloweenBg = LoadTexture("src/resources/images/graveyard.png"); 
        SetTextureFilter(g_halloweenBg, TEXTURE_FILTER_BILINEAR); 
        g_halloweenBgLoaded = true; 
    } 
} 
static inline void UnloadHalloweenBg(){ 
    if (!g_halloweenBgLoaded) return; 
    UnloadTexture(g_halloweenBg); 
    g_halloweenBgLoaded = false; 
} 

static inline void LoadHalloweenMistIfNeeded(){                                   
    if (g_mistOn) return;                                                         
    g_mistShader = LoadShader(0, "src/resources/shaders/mist.fs");                
    g_mist_uTime  = GetShaderLocation(g_mistShader, "uTime");                     
    g_mist_uRes   = GetShaderLocation(g_mistShader, "uResolution");               
    g_mist_uAlpha = GetShaderLocation(g_mistShader, "uAlpha");                    
    g_mist_uTint  = GetShaderLocation(g_mistShader, "uTint");                     
    float res[2] = { (float)GetScreenWidth(), (float)GetScreenHeight() };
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

static Texture2D g_christmasBg{};
static bool g_christmasBgLoaded = false;
static inline void LoadChristmasBgIfNeeded(){
    if (g_christmasBgLoaded) return;
    const char* path = nullptr;
    if (FileExists("src/resources/images/presents.png")) path = "src/resources/images/presents.png";
    else if (FileExists("src/resources/images/present.png")) path = "src/resources/images/present.png";
    if (path){
        g_christmasBg = LoadTexture(path);
        SetTextureFilter(g_christmasBg, TEXTURE_FILTER_BILINEAR);
        g_christmasBgLoaded = true;
    }
}
static inline void UnloadChristmasBg(){
    if (!g_christmasBgLoaded) return;
    UnloadTexture(g_christmasBg);
    g_christmasBgLoaded = false;
}

// Apply theme palette to menu UI
void mainMenuState::applyThemePalette(const Theme& th){
    if (th.id == "classic") {
        titleLabel.setColor(WHITE);
        subtitleLabel.setColor(WHITE);
        scoreLabel.setColor(WHITE);

        // classic button text stays white
        themesButton.setTextColor(WHITE);
        playButton.setTextColor(WHITE);
        scoreboardButton.setTextColor(WHITE);
        optionsButton.setTextColor(WHITE);
        quitButton.setTextColor(WHITE);

        auto applyClassic=[&](app::ui::Button& b){
            b.setBackgroundColor({255,255,255, 33});   // translucent white (idle)
            b.setHoverColor     ({255,255,255,150});   // brighter on hover
            b.setPressedColor   ({200,200,200,180});   // grey-ish press
        };
        applyClassic(themesButton);
        applyClassic(scoreboardButton);
        applyClassic(optionsButton);
        applyClassic(quitButton);

        playButton.setBackgroundColor({50, 200, 50, 200});
        playButton.setHoverColor({70, 220, 70, 255});
        playButton.setPressedColor({30, 150, 30, 255});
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

        // overriding christmas main text on main menu screen
        if (th.id == "christmas") {
            Color c = {110, 0, 0, 200};
            Color yellow = {230, 194, 64, 255};
            titleLabel.setColor(c);
            subtitleLabel.setColor(c);
            // scoreLabel.setColor(c);
            scoreLabel.setColor(yellow);
        }
    }
} 

mainMenuState::mainMenuState(StateMachine& sm) : 
    stateMachine(sm),
    playButton(
        (GetScreenWidth() - 500) / 2.0f,
        GetScreenHeight() / 2.0f - 80,
        500, 100, "PLAY", 55, [this] () {
            // On click, change to GameState (placeholder level data for now)
            // You would replace LevelData{} with actual level selection logic
            // stateMachine.changeState...
			//const Level level = Level::loadLevel(1);
            stateMachine.pushState(std::make_unique<levelSelectorState>(stateMachine));
        }
    ),
    themesButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + buttonOffsetY,
        80, 80, "", 40, [this](){
            stateMachine.pushState(std::make_unique<themeStoreState>(stateMachine));
        }
    ),
    scoreboardButton(
        (GetScreenWidth() - 400) / 2.0f + 105,
        GetScreenHeight() / 2.0f + buttonOffsetY,
        80, 80, "", 40, [this] () {
            stateMachine.pushState(std::make_unique<statsState>(stateMachine));
        }
    ),
    optionsButton(
        (GetScreenWidth() - 400) / 2.0f + 210,
        GetScreenHeight() / 2.0f + buttonOffsetY,
        80, 80, "", 40, [this] () {
            stateMachine.pushState(std::make_unique<optionsState>(stateMachine));
        }
    ),
    quitButton(
        (GetScreenWidth() - 400) / 2.0f + 315,
        GetScreenHeight() / 2.0f + buttonOffsetY,
        80, 80, "", 40, [this] () {
            stateMachine.popState();
        }
    ),
    titleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f }, "STACKLE", 160, WHITE, app::ui::TextAlignment::CENTER),
    subtitleLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f + 100 }, "THE BLOCK GAME", 60, WHITE, app::ui::TextAlignment::CENTER),
    scoreLabel({ 95, 45 }, "Money: 0", 38, WHITE, app::ui::TextAlignment::CENTER)
{
    // Init theme-related caches for menu
    _themeIdCache.clear();
    _pointsCache = -1;
}

void mainMenuState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.

    // Apply theme, score and label; music is handled in App.cpp
    {
        PlayerData pd; pd.load();
        ThemeManager::setSelected(pd.getSelectedTheme());
        const Theme& th = ThemeManager::current();

        titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);

        themesIcon.load("src/resources/icons/storefront.fill.png");
        themesIcon.setSize(44.0f);

        scoreboardIcon.load("src/resources/icons/trophy.fill.png");
        scoreboardIcon.setSize(44.0f);

        optionsIcon.load("src/resources/icons/gearshape.fill.png");
        optionsIcon.setSize(44.0f);

        quitIcon.load("src/resources/icons/door.exit.left.png");
        quitIcon.setSize(40.0f);

        currencyIcon.load("src/resources/icons/dollarsign.circle.png");
        currencyIcon.setSize(44.0f);

        _pointsCache = pd.getTotalScore();
        scoreLabel.setText(std::to_string(_pointsCache));

        std::string s = std::to_string(_pointsCache);
        // adjust position based on length
        if (s.length() == 3) scoreLabel.setPosition({110, 45});
        if (s.length() == 4) scoreLabel.setPosition({120, 45});

        applyThemePalette(th);

        // Snow effect setup reset per-entry
        _snowInit = false;
        if (th.effect == ThemeEffect::Snow && !_snowInit) { _snow.init(180); _snowInit = true; }
        _themeIdCache = th.id;

        // Halloween mist toggle on enter
        if (th.id == "halloween") {                       
            LoadHalloweenMistIfNeeded();                  
            LoadHalloweenBgIfNeeded();                    
        } else {                                                                               
            UnloadHalloweenMist();                        
            UnloadHalloweenBg();                          
        }

        if (th.id == "christmas") LoadChristmasBgIfNeeded();
        else UnloadChristmasBg();

        if (th.id == "minecraft") LoadMinecraftBgIfNeeded();
        else UnloadMinecraftBg();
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
        scoreLabel.setText(std::to_string(_pointsCache));
        std::string s = std::to_string(_pointsCache);
        if (s.length() == 3) scoreLabel.setPosition({110, 45});
        if (s.length() == 4) scoreLabel.setPosition({120, 45});
    }

    const std::string currentThemeId = pd.getSelectedTheme();
    if (currentThemeId != _themeIdCache) {
        ThemeManager::setSelected(currentThemeId);
        const Theme& th = ThemeManager::current();
        applyThemePalette(th);

        if (th.effect == ThemeEffect::Snow) {
            if (!_snowInit) { _snow.init(180); _snowInit = true; }
        } else {
            _snowInit = false;
        }
        _themeIdCache = currentThemeId;

        // halloween shader
        if (th.id == "halloween") {                       
            LoadHalloweenMistIfNeeded();                  
            LoadHalloweenBgIfNeeded();                    
        } else {                                                                               
            UnloadHalloweenMist();                        
            UnloadHalloweenBg();                          
        }

        if (th.id == "christmas") LoadChristmasBgIfNeeded();
        else UnloadChristmasBg();

        if (th.id == "minecraft") LoadMinecraftBgIfNeeded();
        else UnloadMinecraftBg();
    }

    if (ThemeManager::current().effect == ThemeEffect::Snow && _snowInit) { _snow.update(dt); }  

    if (g_mistOn) {                                                             
        g_mistTime += dt;                                                       
        SetShaderValue(g_mistShader, g_mist_uTime, &g_mistTime, SHADER_UNIFORM_FLOAT); 
    }     

    const Theme& th = ThemeManager::current();
    if (th.id == "minecraft" && g_mcLoaded) {
        g_mcTimer += dt;
        const float frameTime = 1.0f / g_mcFPS;

        while (g_mcTimer >= frameTime) {
            g_mcTimer -= frameTime;
            g_mcFrameIdx = (g_mcFrameIdx + 1) % (int)g_mcFrames.size(); // LOOP forever
        }
    } 
}

void mainMenuState::render() {
    const Theme& th = ThemeManager::current();

    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    if (th.id == "halloween" && g_halloweenBgLoaded) { 
        Rectangle src = { 0, 0, (float)g_halloweenBg.width, (float)g_halloweenBg.height }; 
        Rectangle dst = { 0, 0, (float)sw, (float)sh };

        DrawTexturePro(g_halloweenBg, src, dst, {0,0}, 0.0f, WHITE); 
        Color __overlay = { 0, 0, 0, (unsigned char)(0.20f * 255) };
        DrawRectangle(0,0,sw,sh, __overlay);
    } 
    else if (th.id == "christmas" && g_christmasBgLoaded) {
        Rectangle src = { 0, 0, (float)g_christmasBg.width, (float)g_christmasBg.height };
        Rectangle dst = { 0, 0, (float)sw, (float)sh };
        DrawTexturePro(g_christmasBg, src, dst, {0,0}, 0.0f, WHITE);
    }
    else if (th.id == "minecraft" && g_mcLoaded) {
        Texture2D &f = g_mcFrames[g_mcFrameIdx];
        Rectangle src = { 0, 0, (float)f.width, (float)f.height };
        Rectangle dst = { 0, 0, (float)sw, (float)sh };
        DrawTexturePro(f, src, dst, {0,0}, 0.0f, WHITE);
    }
    else { 
        DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom); 
    }

    // Mist draws between background and UI (behind text/buttons)
    if (g_mistOn) {                                                             
        float res[2] = { (float)sw, (float)sh };
        SetShaderValue(g_mistShader, g_mist_uRes, res, SHADER_UNIFORM_VEC2);    
        SetShaderValue(g_mistShader, g_mist_uAlpha, &g_mistAlpha, SHADER_UNIFORM_FLOAT); 
        BeginBlendMode(BLEND_ALPHA); 
        BeginShaderMode(g_mistShader);                                          
        DrawRectangle(0,0,sw,sh, WHITE);
        EndShaderMode();                                                        
        EndBlendMode(); 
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

    Rectangle themesRect = themesButton.getRect();
    float themesX = themesRect.x + themesRect.width / 2.0f;
    float themesY = themesRect.y + themesRect.height / 2.0f;
    themesIcon.render(themesX, themesY, WHITE);

    Rectangle scoreboardRect = scoreboardButton.getRect();
    float scoreboardX = scoreboardRect.x + scoreboardRect.width / 2.0f;
    float scoreboardY = scoreboardRect.y + scoreboardRect.height / 2.0f;
    scoreboardIcon.render(scoreboardX, scoreboardY, WHITE);

    Rectangle optionsRect = optionsButton.getRect();
    float optionsX = optionsRect.x + optionsRect.width / 2.0f;
    float optionsY = optionsRect.y + optionsRect.height / 2.0f;
    optionsIcon.render(optionsX, optionsY, WHITE);

    Rectangle quitRect = quitButton.getRect();
    float quitX = quitRect.x + quitRect.width / 2.0f;
    float quitY = quitRect.y + quitRect.height / 2.0f - 7.5f;
    quitIcon.render(quitX, quitY, WHITE);

    Color yellow = {230, 194, 64, 255};
    Color moneyCol = (th.id == "christmas") ? yellow : WHITE;
    currencyIcon.render(45.0f, 45.0f, moneyCol);
}

void mainMenuState::onExit() {
    UnloadFont(titleFont);
    UnloadHalloweenMist();
    UnloadHalloweenBg();
    UnloadChristmasBg();
    UnloadMinecraftBg();
    themesIcon.unload();
    scoreboardIcon.unload();
    optionsIcon.unload();
}
