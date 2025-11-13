// filepath: src/app/states/gameState.cpp
#include "gameState.h"
#include "raylib.h"
#include <algorithm>
#include <memory>   // for std::make_unique
#include <fstream>  // for ifstream used to read levelsList.json
#include <stdexcept>
#include <string>

#include "app/states/mainMenuState.h" // so we can go back to main menu or wherever
#include "core/level.h"
#include "core/progressManager.h" // tracking completion/unlock which levels
#include "third_party/nlohmann/json.hpp"

using nlohmann::json;

// Helper: given a levelId, look up the corresponding file path from levelsList.json. Somehow this namespace thing works.
namespace {
    std::string getLevelFilePathById(int levelId) {
        std::ifstream f("src/levels/levelsList.json");
        if (!f) {
            throw std::runtime_error("Cannot open src/levels/levelsList.json");
        }

        json j;
        f >> j;

        if (!j.contains("levels") || !j["levels"].is_array()) {
            throw std::runtime_error("levelsList.json missing 'levels' array");
        }

        for (const auto& entry : j["levels"]) {
            int id = entry.value("id", -1);
            if (id == levelId) {
                return entry.at("file").get<std::string>();
            }
        }

        throw std::runtime_error("No level with id=" + std::to_string(levelId) + " in levelsList.json");
    }
}

//////////////////////////

// GameState constructor containing reference to the State Machine and the actual Game Board
GameState::GameState(const LevelData& level, StateMachine& stateMachineInstance, int levelIdValue): stateMachine(stateMachineInstance),gameBoard(level),levelId(levelIdValue)
{
    levelLabelText = std::string("Level: ") + level.name; // text for name of curr level (ex: Level: level_01")
}


// Run when GameState becomes active (example stuff it might do: reset score/timers)
void GameState::onEnter(){}


// Called once every frame to handle player input (probably where the drag and drop logic goes)
void GameState::handleInput(){
    // Screen dimensions (used for both x button and temp button)
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());

    // exit button (top right square X button)
    float buttonSize = 32.0f;
    float padding = 20.0f;

    Rectangle exitRect{screenW - padding - buttonSize, padding,buttonSize,buttonSize};

    //// Start logic for x button at top right of screen ////
    Vector2 mouse = GetMousePosition(); // mouse - mouse position holder var
    exitHovered = CheckCollisionPointRec(mouse, exitRect); // exitHovered - boolean if mouse is over x button
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && exitHovered) { exitPressed = true;} // mouse over x button and pressed - so mark button as currently active

    // exitPressed means x button was clicked and exitHovered here means mouse released, so change user state
    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        if (exitPressed && exitHovered) {
            stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            return;
        }
        exitPressed = false;
    }

    if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON)) { exitPressed = false;} // if mouse isn't held down, clear the pressed variable (for when hover x button, left click, but drag mouse away, so you don't want to change state)
    //// End logic for x button at top right of screen ////


    //// Start logic for TEMP "Complete Level" button at bottom-right of screen ////
    // Temporary dev button (green box with "temp" text):
    // WHEN PRESSED: 1) Marks the current level as completed in ProgressManager
    // WHEN PRESSED: 2) Unlocks the next level (if not final level)
    // WHEN PRESSED: 3) Current Game State go to next level (if next level exists), but if final level, state goes to Main Menu

    float tempButtonWidth  = 320.0f;
    float tempButtonHeight = 50.0f;
    float tempPadding      = 20.0f;

    Rectangle tempRect{screenW - tempPadding - tempButtonWidth - 30.0f, screenH - tempPadding - tempButtonHeight - 40.0f, tempButtonWidth, tempButtonHeight};

    tempCompleteHovered = CheckCollisionPointRec(mouse, tempRect);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && tempCompleteHovered) {
        tempCompletePressed = true;
    }

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        if (tempCompletePressed && tempCompleteHovered) {
            // When fully clicked, treat this as "level completed".
            auto& progress = ProgressManager::getInstance();
            progress.completeLevel(levelId);

            constexpr int FINAL_LEVEL_ID = 4;

            if (levelId < FINAL_LEVEL_ID) {
                int nextLevelId = levelId + 1;
                try {
                    // Use levelsList.json to look up filename for the next level.
                    std::string nextPath = getLevelFilePathById(nextLevelId);
                    LevelData nextLevel = LevelLoader::fromFile(nextPath);

                    // Switch to GameState for next level.
                    stateMachine.changeState(std::make_unique<GameState>(nextLevel, stateMachine, nextLevelId));
                } catch (const std::exception&) {
                    // If anything goes wrong loading the next level, fall back to main menu.
                    stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
                }
            } else {
                // If this is the final level (level 4), go back to main menu instead.
                stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            }
            return;
        }
        tempCompletePressed = false;
    }

    if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        tempCompletePressed = false;
    }
    //// End logic for TEMP "Complete Level" button ////



    // [[DROP AND DROP TILE logic maybe/perhaps goes here]] for later~ NOT IMPLEMENTED YET
}


// Useful for time-based logic (example stuff: timers)
void GameState::update(float dt) { // dt - the number of seconds since the last frame
    (void)dt; // doesn't do anything expect suporess terminal warning when ./build.sh
} 


void GameState::render() {
    // Called every frame inside App::render() which is in App.cpp
    // 
    // Note: App::render() does:
    // - BeginDrawing();
    // - ClearBackground(BLACK);
    // - states.render();  // <-- GameState::render() runs here
    // - EndDrawing();
    // 
    // Currently, this DOES NOT call BeginDrawing/EndDrawing here.
    // Currently, this ONLY just draws the board and any in-game UI.

    // P1: background gradient
    Color topBg    = { 150, 200, 255, 255 }; // top of screen - medium light blue
    Color bottomBg = {  90, 140, 220, 255 }; // bottom of screen - darker blue
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), topBg, bottomBg);

    // P2: Get board dimensions (info set in the level data JSON files)
    int rows = gameBoard.rows();
    int cols = gameBoard.cols();

    // Check for invalid neg vals
    if (rows <= 0 || cols <= 0) {
        DrawText("GameState: invalid board (rows/cols <= 0)", 20, 20, 20, RED);
        return;
    }


    // P3: Screen dimensions (set in App.cpp)
    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());

    // P4: Draw level label text (from JSON) 
    int hudFontSize = 32;
    DrawText(levelLabelText.c_str(), 40, 30, hudFontSize, WHITE); // "Level: level_01" on top-left

    // [[P5: for now, Hard Cord score text at the top]]
    const char* scoreText = "Score: 0"; // score text, needs to be dynamic eventually
    int scoreWidth = MeasureText(scoreText, hudFontSize);
    int scoreX = static_cast<int>((screenW - scoreWidth) * 0.5f); // center horizontally
    int scoreY = 30;
    DrawText(scoreText, scoreX, scoreY, hudFontSize, WHITE);

    // P6: X button, top right (for now, goes back to main menu)
    float buttonSize = 32.0f;
    float padding = 20.0f;
    Rectangle exitRect{screenW - padding - buttonSize,padding,buttonSize,buttonSize};

    // X button coloring
    Color exitColorNormal  = WHITE;
    Color exitColorHover   = { 200, 200, 200, 255 }; // Hover - Gray
    Color exitColorPressed = {  80,  80,  80, 255 }; // Active - Black
    Color exitColor = exitColorNormal;
    if (exitPressed) {
        exitColor = exitColorPressed;
    } else if (exitHovered) {
        exitColor = exitColorHover;
    }

    DrawRectangleLinesEx(exitRect, 2.0f, exitColor);  // Draw X button

    // Draw the "X" inside the square using two diagonal lines
    float inset = 6.0f;
    Vector2 a1{ exitRect.x + inset,                 exitRect.y + inset };
    Vector2 a2{ exitRect.x + exitRect.width - inset, exitRect.y + exitRect.height - inset };
    Vector2 b1{ exitRect.x + inset,                 exitRect.y + exitRect.height - inset };
    Vector2 b2{ exitRect.x + exitRect.width - inset, exitRect.y + inset };
    DrawLineEx(a1, a2, 2.0f, exitColor); /////// draw X first diagonal
    DrawLineEx(b1, b2, 2.0f, exitColor); /////// draw second X diagonal with hover/pressed color

    // P7: Set margins to board so like its not stuck to game window border (adjust as needed when adding tiles)
    const float margin = 160.0f;

    const float maxBoardW = screenW  - 2.0f * margin;
    const float maxBoardH = screenH - 2.0f * margin;

    // P8: Compute cell size so the board fits within maxBoardW x maxBoardH.
    const float cellSize = std::min(maxBoardW / static_cast<float>(cols), maxBoardH / static_cast<float>(rows));

    // P9: Compute Game Board pixel width and height.
    const float boardPixelW = cellSize * static_cast<float>(cols);
    const float boardPixelH = cellSize * static_cast<float>(rows);

    // P10: Center board
    const float originX = (screenW  - boardPixelW) * 0.5f; // top-left x
    const float originY = (screenH - boardPixelH) * 0.5f; // top-left y

    // P11: Colors (temporary for now)
    Color voidCellColor     = {  60,  60,  60, 255 }; // non-playable cells (mask == 0) - dark gray (like a crossword)
    Color playableCellColor = { 255, 255, 255, 255 }; // empty playable cells - white
    Color filledCellColor   = { 255, 120, 180, 255 }; // cells with a piece id - pink so it stands out
    Color gridLineColor     = { 160, 160, 160, 255 }; // outlines between cells - gray
    Color boardBorderColor  = { 0, 0, 0, 255 }; // Separate color for the outer board border (pure black)

    // P12: Draw each cell.

    //// Mask/grid logic written in board.cpp

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            Pos p{ r, c };

            Rectangle cellRect{
                originX + static_cast<float>(c) * cellSize,
                originY + static_cast<float>(r) * cellSize,
                cellSize,
                cellSize
            };

            if (!gameBoard.isPlayable(p)) {
                // mask == 0: "hole" / void cell.
                DrawRectangleRec(cellRect, voidCellColor);
            } else {
                // mask == 1: playable.
                DrawRectangleRec(cellRect, playableCellColor);

                int cellValue = gameBoard.cell(p); // -1 empty, >=0 = piece id

                if (cellValue != -1) { DrawRectangleRec(cellRect, filledCellColor);} // TEMPORARILY just color filled cells differently.
            }

            // Outline every cell so the grid is visible.
            DrawRectangleLinesEx(cellRect, 2.0f, gridLineColor);
        }
    }

    // P13: After all cells are drawn, draw a border around the entire board rectangle in black
    Rectangle boardRect{ originX, originY, boardPixelW, boardPixelH};
    DrawRectangleLinesEx(boardRect, 4.0f, boardBorderColor);

    // P14: Label to be clear what stage in development we're at
    DrawText("Temporary placeholder Game Screen (need to adjust color/styling/sizing and implement drag and drop/buttons/other functionality (tiles, score, timer, etc))", 40, GetScreenHeight() - 50, 18, WHITE);

    // P15: Draw TEMP "Complete Level" button on top of everything else so it's visible (THIS IS TEMPORARY FOR DEVELOPMENT PURPOSES)
    // (Dev button bc we still need to talk about scoring, and like extra data structures which haven't been implemented yet)
    // Care: if changing the temp button values, must also update the clickable area (same variable name, higher in file)
    float tempButtonWidth  = 320.0f;
    float tempButtonHeight = 50.0f;
    float tempPadding      = 20.0f;

    Rectangle tempRect{
        screenW - tempPadding - tempButtonWidth - 30.0f,
        screenH - tempPadding - tempButtonHeight - 40.0f,
        tempButtonWidth,
        tempButtonHeight
    };

    Color tempNormal  = {  40, 190,  90, 255 }; // main green
    Color tempHover   = {  60, 215, 115, 255 }; // lighter when hovered
    Color tempPressed = {  20, 150,  70, 255 }; // darker when pressed

    Color tempBg = tempNormal;
    if (tempCompletePressed) {
        tempBg = tempPressed;
    } else if (tempCompleteHovered) {
        tempBg = tempHover;
    }

    DrawRectangleRounded(tempRect, 0.35f, 8, tempBg);

    const char* tempLabel = "MARK LEVEL AS COMPLETED (dev use)";
    int tempFontSize = 16;
    int tempTextWidth = MeasureText(tempLabel, tempFontSize);
    int tempTextX = static_cast<int>(tempRect.x + (tempRect.width - tempTextWidth) * 0.5f);
    int tempTextY = static_cast<int>(tempRect.y + (tempRect.height - tempFontSize) * 0.5f);
    DrawText(tempLabel, tempTextX, tempTextY, tempFontSize, WHITE);
}

// Called when leaving the game state (example stuff: unload dynamic data)
void GameState::onExit() {
}
