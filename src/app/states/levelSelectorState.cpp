#include "levelSelectorState.h"
#include "../stateMachine.h"
#include "../ui/components/Button.h"
#include "../ui/components/label.h"
#include "raylib.h"
#include "../../core/saveData.h"
#include "../../core/saveManager.h"
#include "gameState.h"

levelSelectorState::levelSelectorState(StateMachine& sm) :
    stateMachine(sm),
    playButton1(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f - 140,
        400, 80, "Level 1", 40, [this] () {
        // On click, changes to corresponding level
       // Replace below with corresponding level 1
        const LevelData level = LevelLoader::fromFile("src/levels/exampleLevel.json");
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 1));
        }
    ),
    playButton2(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f,
        400, 80, "Level 2", 40, [this] () {
        // On click, changes to corresponding level
       // Replace below with corresponding level 2
        const LevelData level = LevelLoader::fromFile("src/levels/exampleLevel.json");
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 1));
        }
    ),
    playButton3(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 140,
        400, 80, "Level 3", 40, [this] () {
        // On click, changes to corresponding level
        // Replace below with corresponding level 3
        const LevelData level = LevelLoader::fromFile("src/levels/exampleLevel.json");
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 1));
        }
    ),
    backButton(
        20, 20,
        50, 50, "<", 40, [this] () {
        // On click, changes back to main menu state
        stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
        }
    ),
    selectLabel({ GetScreenWidth() / 2.0f, GetScreenHeight() * 0.15f }, "SELECT LEVEL", 160, WHITE, app::ui::TextAlignment::CENTER)
{
    // Currently empty constructor body
}

void levelSelectorState::onEnter() {
    // Initialize menu elements: title, buttons (exit, level select, stats, options).
    // Example: Load textures, set positions, etc.
    // For simplicity, assume buttons are created here.
    currentSave = loadSave("save1.json");
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);
}

void levelSelectorState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to correct level state

    // Highest level is at least 1, updating level 1
    if (currentSave.highestLevelUnlocked >= 1){
        playButton1.setLabel("Level 1");
        if (currentSave.savedLevels[0].completed == true){
            playButton1.setLabel("Level 1 (completed)");
        }
        playButton1.update();
    }
    else{
        greyButton(playButton1);
    }
    // Highest level is at least 2, updating level 2
    if (currentSave.highestLevelUnlocked >= 2){
        playButton2.setLabel("Level 2");
        if (currentSave.savedLevels[1].completed == true){
            playButton2.setLabel("Level 2 (completed)");
        }
        playButton2.update();
    }
    else{
        greyButton(playButton2);
    }
    // Highest level is at least 3, updating level 3
    if (currentSave.highestLevelUnlocked >= 3){
        playButton3.setLabel("Level 3");
        if (currentSave.savedLevels[2].completed == true){
            playButton3.setLabel("Level 3 (completed)");
        }
        playButton3.update();
    }
    else{
        greyButton(playButton3);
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
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);

    selectLabel.render(titleFont);

    playButton1.render(titleFont);
    playButton2.render(titleFont);
    playButton3.render(titleFont);
    backButton.render(titleFont);

    drawStars(playButton1.getRect().x + 400 + 10, playButton1.getRect().y + 40, currentSave.savedLevels[0].stars);
    drawStars(playButton2.getRect().x + 400 + 10, playButton2.getRect().y + 40, currentSave.savedLevels[1].stars);
    drawStars(playButton3.getRect().x + 400 + 10, playButton3.getRect().y + 40, currentSave.savedLevels[2].stars);
}

void levelSelectorState::onExit() {
    // Cleanup: Free resources, save state if needed.
    // Don't unload the default font if our custom one failed to load
    UnloadFont(titleFont);
}

// Helper function to "grey out" buttons
void levelSelectorState::greyButton(app::ui::Button& button) {
    button.setLabel("LOCKED");
    button.setBackgroundColor({100, 100, 100, 150});
    button.setHoverColor({100, 100, 100, 150});
    button.setPressedColor({80, 80, 80, 150});
}

// Helper function to draw stars
void levelSelectorState::drawStars(int x, int y, int count) {
    int starSize = 24;
    int starSpacing = 10;

    for(int i = 0; i < count; i++){
        // add star sprite later when there is access
        DrawRectangle(x + i * (starSize + spacing), y, starSize, starSize, GOLD);
    }
}



