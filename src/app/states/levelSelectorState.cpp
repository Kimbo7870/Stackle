#include "optionsState.h"
#include "mainMenuState.h"
#include "levelSelectorState.h"
#include "gameState.h"
#include "core/level.h"
#include "core/playerData.h"
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Label.h"
#include "raylib.h"
#include <string>

// NEW CODE //
#include "app/ui/components/ThemeManager.h"  ///

// NEW CODE //
static inline void applyClassicButton(app::ui::Button& b){          ///
    b.setBackgroundColor({255,255,255, 33});  /// translucent white
    b.setHoverColor     ({255,255,255,150});  ///
    b.setPressedColor   ({200,200,200,180});  ///
}                                                                   ///

// NEW CODE //
static inline void applyThemeButton(app::ui::Button& b, const Theme& th){ ///
    b.setBackgroundColor(th.buttonBg);      /// 
    b.setHoverColor     (th.buttonHover);   ///
    b.setPressedColor   (th.buttonPressed); ///
}                                                                      ///

levelSelectorState::levelSelectorState(StateMachine& sm) :
    stateMachine(sm),
    backButton(
        17.0f, 17.0f,
        50, 50, "", 0, [this] () {
        // On click, changes back to main menu state
        stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
        }
    ),
    backIcon(),
    selectLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f }, "SELECT LEVEL", 160, WHITE, app::ui::TextAlignment::CENTER)
{
    const int totalLevels = 10;
    const float buttonWidth = 180.0f;
    const float buttonHeight = 180.0f;
    const float buttonSpacing = 50.0f;
    const int cols = 5;

    const float gridSize = cols * buttonWidth + (cols - 1) * buttonSpacing;

    const float startX = (GetScreenWidth() - gridSize) / 2.0f;
    const float startY = GetScreenHeight() * 0.25f;

    levelButtons.reserve(totalLevels);

    for(int i = 0; i < totalLevels; i++){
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

    starIcon.load("src/resources/icons/star.fill.png");
    starIcon.setSize(24.0f);

    // NEW CODE // apply theme AFTER assets are ready
    {                                                                     ///
        const Theme& th = ThemeManager::current();                        ///
        // label color follows theme
        selectLabel.setColor(th.textPrimary);                             ///
        // back button styling
        if (th.id == "classic") applyClassicButton(backButton);           ///
        else                     applyThemeButton(backButton, th);        ///
        // default styling for all level buttons (unlocked ones keep this)
        for (auto& b : levelButtons){                                     ///
            if (th.id == "classic") applyClassicButton(b);                ///
            else                     applyThemeButton(b, th);             ///
        }                                                                 ///
    }                                                                     ///
}

void levelSelectorState::setButtonLabel(app::ui::Button& button, const int buttonNumber) {
    const auto highest = playerData.getHighestLevelUnlocked();
    if (highest >= buttonNumber) {
        const auto labelString = "Level " + std::to_string(buttonNumber);
        button.setLabel(labelString);
        button.update();
    } else
        greyButton(button);
}

void levelSelectorState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to correct level state
    for (int i = 0; i < levelButtons.size(); i++) {
        setButtonLabel(levelButtons[i], i + 1);
        levelButtons[i].update();
    }
    // constant button always checking for user input
    backButton.update();
}

void levelSelectorState::update(float dt) {
    // Update menu logic: Animate buttons, check for hover effects, etc.
    // dt is delta time for frame-rate independent updates.
}

// Renders the background rectangle, label, buttons, and stars [placeholder]
void levelSelectorState::render() {
    // Draw themed background first
    const Theme& th = ThemeManager::current();                                        /// 
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), th.bgTop, th.bgBottom); //EEE

    selectLabel.render(titleFont);

    for (int i = 0; i < levelButtons.size(); i++) {
        levelButtons[i].render(titleFont);
        drawStars(levelButtons[i].getRect(), playerData.getStars(i + 1));
    }

    backButton.render(titleFont);

    Rectangle btnRect = backButton.getRect();
    float iconX = btnRect.x + btnRect.width / 2.0f;
    float iconY = btnRect.y + btnRect.height / 2.0f + 2.5f;
    backIcon.render(iconX, iconY, WHITE);
}

void levelSelectorState::onExit() {
    // Cleanup: Free resources, save state if needed.
    // Don't unload the default font if our custom one failed to load
    UnloadFont(titleFont);
    backIcon.unload();
    starIcon.unload();
}

// Helper function to "grey out" buttons
void levelSelectorState::greyButton(app::ui::Button& button) {
    button.setLabel("LOCKED");
    button.setBackgroundColor({100, 100, 100, 150});
    button.setHoverColor({100, 100, 100, 150});
    button.setPressedColor({80, 80, 80, 150});
}

// Helper function to draw stars
void levelSelectorState::drawStars(const Rectangle& btnRect, int count) {
    const int starSize = 32;
    const int starSpacing = 5;
    
    float totalWidth = count * starSize + (count - 1) * starSpacing;

    const float startX = btnRect.x + (btnRect.width - totalWidth) / 2.0f;
    const float startY = btnRect.y + (btnRect.height - starSize) - 6.0f;

    for (int i = 0; i < count; ++i) {
        float centerX = startX + i * (starSize + starSpacing) + starSize / 2.0f;
        float centerY = startY + starSize / 2.0f;
        starIcon.render(centerX, centerY, WHITE);
    }
}
