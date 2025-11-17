#include "gameOverState.h"

#include "gameState.h"
#include "mainMenuState.h"
#include "core/level.h"
#include <algorithm>
#include <exception>
#include <sstream>

//buttons and ui
gameOverState::gameOverState(StateMachine& sm, int levelId, int finalScore)
    : stateMachine(sm),
      currentLevelId(levelId),
      score(std::max(0, finalScore)),
      titleLabel(
          { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f - 140.0f },
          "Level " + std::to_string(levelId) + " Complete!",
          90,
          WHITE,
          app::ui::TextAlignment::CENTER),
      nextLevelButton(
          (GetScreenWidth() - 400.0f) / 2.0f,
          GetScreenHeight() / 2.0f + 20.0f,
          400.0f,
          80.0f,
          "NEXT LEVEL",
          42,
          [this]() { goToNextLevel(); }),
      retryButton(
          (GetScreenWidth() - 360.0f) / 2.0f,
          GetScreenHeight() / 2.0f + 120.0f,
          360.0f,
          70.0f,
          "REPLAY LEVEL",
          38,
          [this]() { restartLevel(); }),
      homeButton(
          (GetScreenWidth() - 320.0f) / 2.0f,
          GetScreenHeight() / 2.0f + 210.0f,
          320.0f,
          70.0f,
          "MAIN MENU",
          36,
          [this]() { goToMainMenu(); }) {
    nextLevelButton.setBackgroundColor({50, 200, 50, 230});
    nextLevelButton.setHoverColor({70, 220, 70, 255});
    nextLevelButton.setPressedColor({30, 150, 30, 255});

    retryButton.setBackgroundColor({60, 180, 90, 230});
    retryButton.setHoverColor({80, 210, 120, 255});
    retryButton.setPressedColor({40, 130, 70, 255});

    homeButton.setBackgroundColor({40, 60, 100, 220});
    homeButton.setHoverColor({70, 90, 130, 255});
    homeButton.setPressedColor({20, 40, 80, 255});
}
//loads font 
void gameOverState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);
}
//handle buttons
void gameOverState::handleInput() {
    nextLevelButton.update();
    retryButton.update();
    homeButton.update();

    if (IsKeyPressed(KEY_ESCAPE)) {
        goToMainMenu();
    }

    if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) && FileExists(buildLevelPath(currentLevelId + 1).c_str())) {
        goToNextLevel();
    }
}
///////////////////////////////////////////////////unused/////////////////////////////////////////////////////
void gameOverState::update(float dt) {
    (void)dt;    
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////

void gameOverState::render() {
    //background
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);
    //font and score
    titleLabel.render(font);
    std::string scoreText = "Final Score: " + std::to_string(score);
    Vector2 size = MeasureTextEx(font, scoreText.c_str(), 54.0f, 1.0f);
    Vector2 pos = { GetScreenWidth() / 2.0f - size.x / 2.0f, GetScreenHeight() / 2.0f - 20.0f };
    DrawTextEx(font, scoreText.c_str(), pos, 54.0f, 1.0f, WHITE);
    //buttons
    nextLevelButton.render(font);
    retryButton.render(font);
    homeButton.render(font);
}
//unloads
void gameOverState::onExit() {
    UnloadFont(font);
}

//restart level by trying to load level with the same id
void gameOverState::restartLevel() {
    try {
        const Level level = Level::loadLevel(currentLevelId);
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, currentLevelId));
    } catch (const std::exception& ex) {
        TraceLog(LOG_WARNING, "Failed to reload level %d: %s", currentLevelId, ex.what());
        goToMainMenu();
    } catch (...) {
        TraceLog(LOG_WARNING, "Failed to reload level %d due to unknown error", currentLevelId);
        goToMainMenu();
    }
}

//next level by loading the level with level id + 1 
void gameOverState::goToNextLevel() {
    int nextLevel = currentLevelId + 1;

    // level doesn't exist (last level)
    if (!FileExists(buildLevelPath(nextLevel).c_str())) {
        TraceLog(LOG_INFO, "Next level %d does not exist — returning to main menu", nextLevel);
        goToMainMenu();
        return;
    }

    try {
        const Level level = Level::loadLevel(nextLevel);
        stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, nextLevel));
    } catch (const std::exception& ex) {
        TraceLog(LOG_WARNING, "Failed to load next level %d: %s", nextLevel, ex.what());
        goToMainMenu();
    } catch (...) {
        TraceLog(LOG_WARNING, "Failed to load next level %d due to unknown error", nextLevel);
        goToMainMenu();
    }
}
//go to main menu
void gameOverState::goToMainMenu() {
    stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
}
//helper to build file path 
std::string gameOverState::buildLevelPath(int levelId) const {
    std::ostringstream oss;
    oss << "src/levels/level_" << levelId << ".json";
    return oss.str();
}
