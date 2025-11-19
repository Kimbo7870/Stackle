/*
 * gameState.h
 *
 *  Author:
 *
 *      The main gameplay state where players interact with the puzzle board.
 *      Manages:
 *          - Live grid board state and piece placement
 *          - Player input handling (mouse + keyboard)
 *          - Frame-by-frame game logic and piece movement
 *          - Rendering board, pieces, and game UI
 *          - Transitions to levelCompletedState on win or back to menu
 */

#pragma once
#include "app/stateMachine.h"
#include "core/board.h"
#include "core/level.h"
#include "core/tile.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Icon.h"
#include <vector>
#include "raylib.h"

class GameState : public IState {
public:
    // GameState constructor
    // - level: LevelData describing one puzzle (rows/cols, boardMask, pieces)
    // - stateMachineInstance: reference to the global StateMachine
    // - levelIdValue: numeric ID for this level (1..4 per RAD)
    GameState(const Level& level, StateMachine& stateMachineInstance, int levelIdValue);

    // call onEnter when gameState becomes the active state, which sets up buttons and behaviors of GUI
    void onEnter() override;

    // call handleInput when player input happens
    void handleInput() override;

    // call update when use delta time frame i think if that makes sense, so far, unused
    void update(float dt) override;

    // call render for each frame that draws on the main menu (like drawing background, text, and buttons)
    void render() override;

    // call onExit when removing the state, so far, unused
    void onExit() override;

    struct DraggablePiece {
		Tile    tile;          // logical piece (id + shape)
		Vector2 position;      // current top-left position on screen
		Vector2 homePosition;  // where it lives in the "tray"
		int     rotation = 0;  // 0..3
		bool    isDragging = false;
		bool    isPlaced   = false;
		Vector2 dragOffset{0.0f, 0.0f}; // mouse offset inside the piece
		Pos     anchorPos{0, 0};        // board anchor cell when placed
	};

private:
    StateMachine& stateMachine; // Reference to global StateMachine
    Board gameBoard; // live board the player fills
    std::vector<DraggablePiece> pieces;  // all draggable pieces for this level
    int activePieceIndex = -1;           // index into pieces, or -1 = none selected
	int movesMade;

    std::string levelLabelText; // from the JSON file, level name, stored here
    int levelId = 1;

    // UI state
    bool exitHovered = false;
    bool exitPressed = false;
	Font hudFont;

    // Options button
    app::ui::Button optionsButton;
    app::ui::Button backButton;
    app::ui::Button restartButton;

    app::ui::Icon optionsIcon;
    app::ui::Icon backIcon;
    app::ui::Icon restartIcon;


    // timer (not shown to user)
    float _timerSeconds = 0.0f;
    bool _timerRunning = true;
};