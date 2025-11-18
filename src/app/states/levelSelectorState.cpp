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

levelSelectorState::levelSelectorState(StateMachine& sm) :
    stateMachine(sm),
    playButton1(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f - 140,
        400, 80, "Level 1", 40, [this] () {
        // On click, changes to corresponding level
        // Replace below with corresponding level 1
        const Level level = Level::loadLevel(1);
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 1));
        }
    ),
    playButton2(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f,
        400, 80, "Level 2", 40, [this] () {
        // On click, changes to corresponding level
       // Replace below with corresponding level 2
        const Level level = Level::loadLevel(2);
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 2));
        }
    ),
    playButton3(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() / 2.0f + 140,
        400, 80, "Level 3", 40, [this] () {
        // On click, changes to corresponding level
        // Replace below with corresponding level 3
        const Level level = Level::loadLevel(3);
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 3));
        }
    ),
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

}

void levelSelectorState::onEnter() {
    playerData.load();
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);

    backIcon.load("src/resources/icons/arrow.backward.png");
    backIcon.setSize(28.0f);

    starIcon.load("src/resources/icons/star.fill.png");
    starIcon.setSize(24.0f);
}

void levelSelectorState::setButtonLabel(app::ui::Button& button, const int buttonNumber) {
	const auto highest = playerData.getHighestLevelUnlocked();
	if (highest >= buttonNumber) {
		const auto labelString = "Level " + std::to_string(buttonNumber);
		button.setLabel(labelString);
		if (highest > buttonNumber)
			button.setLabel(labelString + " (completed)");
		button.update();
	} else
		greyButton(button);
}

void levelSelectorState::handleInput() {
    // Handle user input: Check for button clicks or key presses.
    // Example: If exit button clicked, call stateMachine.changeState(exitState);
    // If level select clicked, change to correct level state
	setButtonLabel(playButton1, 1);
	setButtonLabel(playButton2, 2);
	setButtonLabel(playButton3, 3);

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

    drawStars(playButton1.getRect(), playerData.getStars(1));
    drawStars(playButton2.getRect(), playerData.getStars(2));
    drawStars(playButton3.getRect(), playerData.getStars(3));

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
    const int starSize = 24;
    const int starSpacing = 8;
    const float startX = btnRect.x + btnRect.width + 12.0f;
    const float startY = btnRect.y + (btnRect.height - starSize) / 2.0f;

    for (int i = 0; i < count; ++i) {
        float centerX = startX + i * (starSize + starSpacing) + starSize / 2.0f;
        float centerY = startY + starSize / 2.0f;
        starIcon.render(centerX, centerY, WHITE);
    }
}
