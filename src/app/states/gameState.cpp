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
#include "third_party/nlohmann/json.hpp"

#include "app/ui/components/Label.h" 
using app::ui::Label; 
using app::ui::TextAlignment;   

using nlohmann::json;


// GameState constructor containing reference to the State Machine and the actual Game Board
GameState::GameState(const LevelData& level, StateMachine& stateMachineInstance, int levelIdValue): stateMachine(stateMachineInstance),gameBoard(level),levelId(levelIdValue)
{
    levelLabelText = std::string("Level: ") + level.name; // text for name of curr level (ex: Level: level_01")
}


// Run when GameState becomes active (example stuff it might do: reset score/timers)
void GameState::onEnter(){
    hudFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 64, nullptr, 250);
}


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

    // P4: Draw HUD text (level label + score) using our shared Label UI component
    int hudFontSize = 48;

    Font uiFont = hudFont;

    {
        Vector2 levelLabelPos{ 80.0f, 40.0f };
        Label levelLabel(
            levelLabelPos,
            levelLabelText,
            hudFontSize,
            WHITE,
            TextAlignment::RIGHT 
        );
        levelLabel.render(uiFont);
    }

    // Score label: for now, just hard-code "Score: 0" and center it at the top of the screen.
    {
        std::string scoreText = "Score: 0"; // TODO: replace 0 with actual score variable once implemented


        Vector2 scoreLabelPos{ screenW * 0.5f, 40.0f };
        Label scoreLabel(
            scoreLabelPos,
            scoreText,
            hudFontSize,
            WHITE,
            TextAlignment::CENTER
        );
        scoreLabel.render(uiFont);
    }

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

   
}

// Called when leaving the game state (example stuff: unload dynamic data)
void GameState::onExit() {
    UnloadFont(hudFont);
}

