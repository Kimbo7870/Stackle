/*
 * gameState.h
 * what it do (in theory so far, can be modified):
 * - Live grid board
 * - Respond to player input (mouse + keyboard)
 * - frame-by-frame game logic
 * - draw board, pieces, UI
 * 
 * NOTE TO TALK TO GROUP ABOUT
 * - More complicated todos: drag and drop logic (not implemented yet, plan for this tbd idk yet)
 */

#ifndef SRC_APP_STATES_GAMESTATE_H_
#define SRC_APP_STATES_GAMESTATE_H_
#include "app/stateMachine.h"
#include "core/board.h" // note: pulls Board, which consequentially pulls LevelData

class GameState : public IState {
public:
    //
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
    StateMachine& stateMachine; // Reference to global StateMachine

    Board gameBoard; // live board the player fills

    std::string levelLabelText; // from the JSON file, level name, stored here

    // current level numeric ID  (start w/ 1)
    int levelId = 1;

    // x button hover state (to change color)
    bool exitHovered = false;
    // x button active state boolean
    bool exitPressed = false;

    // TEMPORARY "Complete Level" button (bottom-right corner)
    bool tempCompleteHovered = false;
    bool tempCompletePressed = false;
};

#endif
