/*
 * gameState.h
 * what it do (in theory so far, can be modified):
 * - Live grid board
 * - Respond to player input (mouse + keyboard)
 * - frame-by-frame game logic
 * - draw board, pieces, UI
 */

#pragma once
#include "app/stateMachine.h"
#include "core/board.h"
#include "../ui/components/Label.h"
#include <vector>

class GameState : public IState {
public:
    // GameState constructor
    // - level: LevelData describing one puzzle (rows/cols, boardMask, pieces)
    // - stateMachineInstance: reference to the global StateMachine
    // - levelIdValue: numeric ID for this level (1..4 per RAD)
    GameState(const LevelData& level, StateMachine& stateMachineInstance, int levelIdValue);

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

private:
    struct DraggablePiece {
        Tile    tile;          // logical piece (id + shape)
        Vector2 position;      // current top-left position on screen
        Vector2 homePosition;  // where it lives in the "tray"
        int     rotation = 0;  // 0..3 (we keep this for later if you add rotation)
        bool    isDragging = false;
        bool    isPlaced   = false;
        Vector2 dragOffset{0.0f, 0.0f}; // mouse offset inside the piece
    };
	static Rectangle computePieceRect(const DraggablePiece& piece, float cellSize);

    StateMachine& stateMachine; // Reference to global StateMachine

    std::vector<DraggablePiece> pieces;  // all draggable pieces for this level
    int activePieceIndex = -1;           // index into pieces, or -1 = none selected
										 //
    Board gameBoard; // live board the player fills

    std::string levelLabelText; // from the JSON file, level name, stored here

    // current level numeric ID  (start w/ 1)
    int levelId = 1;

    // x button hover state (to change color)
    bool exitHovered = false;
    // x button active state boolean
    bool exitPressed = false;

	Font hudFont;
};
