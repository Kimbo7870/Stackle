/*
 * levelSelectorState.cpp
 *
 *  Author:
 *
 *      Implementation of the level selection state. 
 *          - manages level grid rendering button interactions, and transitions to gameplay or back to main menu.
 */

#include "app/states/levelSelectorState.h"
#include "core/playerData.h"
#include "mainMenuState.h"
#include "gameState.h"
#include "core/level.h"
#include "core/theme.h"
#include "app/ui/components/ThemeManager.h"
#include <string>

static inline void applyClassicButton(app::ui::Button& b){
    b.setBackgroundColor({255,255,255, 33});
    b.setHoverColor     ({255,255,255,150});
    b.setPressedColor   ({200,200,200,180});
}
static inline void applyThemeButton(app::ui::Button& b, const Theme& th){
    b.setBackgroundColor(th.buttonBg);
    b.setHoverColor     (th.buttonHover);
    b.setPressedColor   (th.buttonPressed);
}

levelSelectorState::levelSelectorState(StateMachine& sm) :
    stateMachine(sm),
    backButton(
        17.0f, 17.0f,
        50, 50, "", 0, [this] () {
            //stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            stateMachine.popState();
        }
    ),
    backIcon(),
    selectLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f }, "SELECT LEVEL", 160, WHITE, app::ui::TextAlignment::CENTER)
{
    const float buttonWidth = 180.0f;
    const float buttonHeight = 180.0f;
    const float buttonSpacing = 50.0f;
    const int cols = 5;

    const float gridSize = cols * buttonWidth + (cols - 1) * buttonSpacing;
    const float startX = (GetScreenWidth() - gridSize) / 2.0f;
    const float startY = GetScreenHeight() * 0.25f;

    levelButtons.reserve(DEFAULT_LEVEL_COUNT);

    for(int i = 0; i < DEFAULT_LEVEL_COUNT; i++){
        int currentRow = i / cols;
        int currentCol = i % cols;

        float x = startX + currentCol * (buttonWidth + buttonSpacing);
        float y = startY + currentRow * (buttonHeight + buttonSpacing);

        int levelNumber = i + 1;

        levelButtons.emplace_back(
            x,y,
            buttonWidth, buttonHeight,
            std::to_string(levelNumber),
            40,
            [this, levelNumber](){
                if (playerData.getHighestLevelUnlocked() >= levelNumber){
                    const Level level = Level::loadLevel(levelNumber);
                    stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, levelNumber));
                }
            }
        );
    }
}

void levelSelectorState::onEnter() {
    playerData.load();
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);

    backIcon.load("src/resources/icons/arrow.backward.png");
    backIcon.setSize(28.0f);

    // keep available as fallback if you want, though we now render themeIcon in slots
    starIcon.load("src/resources/icons/star.fill.png");
    starIcon.setSize(32.0f);

    const Theme& th = ThemeManager::current();

    _snowInit = false;
    if (th.effect == ThemeEffect::Snow && !_snowInit) {
        _snow.init(180);
        _snowInit = true;
    }

    selectLabel.setColor(th.textPrimary);

    if (th.id == "classic") applyClassicButton(backButton);
    else                    applyThemeButton(backButton, th);
    backButton.setTextColor(th.menuButtonText);

    const std::string path = th.primaryIconPath.empty()
        ? "src/resources/icons/star.fill.png"
        : th.primaryIconPath;
    themeIcon.load(path);
    themeIcon.setSize(32.0f);
    _themeIconCache = th.id;

    for (auto& b : levelButtons){
        if (th.id == "classic") applyClassicButton(b);
        else                    applyThemeButton(b, th);
        b.setTextColor(th.menuButtonText);
    }
}

void levelSelectorState::setButtonLabel(app::ui::Button& button, const int buttonNumber) {
    const auto highest = playerData.getHighestLevelUnlocked();
    if (highest >= buttonNumber) {
        const auto labelString = "Level " + std::to_string(buttonNumber);
        button.setLabel(labelString);
        button.update();
    } else {
        greyButton(button);
    }
}

void levelSelectorState::handleInput() {
    for (int i = 0; i < (int)levelButtons.size(); i++) {
        setButtonLabel(levelButtons[i], i + 1);
        levelButtons[i].update();
    }
    backButton.update();
}

void levelSelectorState::update(float dt) {
    const Theme& th = ThemeManager::current();
    if (th.id != _themeIconCache) {
        const std::string path = th.primaryIconPath.empty()
            ? "src/resources/icons/star.fill.png"
            : th.primaryIconPath;
        themeIcon.load(path);
        themeIcon.setSize(32.0f);
        _themeIconCache = th.id;

        if (th.effect == ThemeEffect::Snow) {
            if (!_snowInit) { _snow.init(180); _snowInit = true; }
        } else {
            _snowInit = false;
        }
    }

    // animate snow each frame if active
    if (th.effect == ThemeEffect::Snow && _snowInit) {
        _snow.update(dt);
    }
}

void levelSelectorState::render() {
    const Theme& th = ThemeManager::current();
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), th.bgTop, th.bgBottom); 

    if (th.effect == ThemeEffect::Snow && _snowInit) {
        _snow.draw();
    }


    selectLabel.render(titleFont);

    for (int i = 0; i < (int)levelButtons.size(); i++) {
        levelButtons[i].render(titleFont);
        drawStars(levelButtons[i].getRect(), playerData.getStars(i + 1)); // draws theme icon in slots
    }

    backButton.render(titleFont);

    Rectangle btnRect = backButton.getRect();
    float iconX = btnRect.x + btnRect.width / 2.0f;
    float iconY = btnRect.y + btnRect.height / 2.0f + 2.5f;
    backIcon.render(iconX, iconY, WHITE);
}

void levelSelectorState::onExit() {
    UnloadFont(titleFont);
    backIcon.unload();
    starIcon.unload();
    _snowInit = false;
}

void levelSelectorState::greyButton(app::ui::Button& button) {
    button.setLabel("LOCKED");
    button.setBackgroundColor({100, 100, 100, 150});
    button.setHoverColor({100, 100, 100, 150});
    button.setPressedColor({80, 80, 80, 150});
}

void levelSelectorState::drawStars(const Rectangle& btnRect, int count) {
    const int starSize = 32;
    const int starSpacing = 5;

    float totalWidth = count * starSize + (count - 1) * starSpacing;
    const float startX = btnRect.x + (btnRect.width - totalWidth) / 2.0f;
    const float startY = btnRect.y + (btnRect.height - starSize) - 6.0f;

    for (int i = 0; i < count; ++i) {
        float centerX = startX + i * (starSize + starSpacing) + starSize / 2.0f;
        float centerY = startY + starSize / 2.0f;
        themeIcon.render(centerX, centerY, WHITE); // replaced star with theme icon
    }
}
