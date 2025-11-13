/*
- Main Menu state for STACKLE (screen u look at when game is loaded)

- Stuff the code will do:
    - Draws the GUI (like title, buttons, background)
    - Shows the menu buttons (Play, Scoreboard, Quit)
        - Quit button closes 
*/

#ifndef SRC_APP_STATES_MAINMENUSTATE_H_
#define SRC_APP_STATES_MAINMENUSTATE_H_

#include "app/stateMachine.h"
#include "app/ui/components/Button.h"


// note: IState is base class that says that every game screen must implement handleInput(), update(), render(), onEnter(), and onExit()
// StateMachine stores POINTERS to IState, so it can call functions ^ without caring about the current specific state (ei main menu, game, pause, etc....)


class mainMenuState : public IState {
public:

    // reference to StateMachine (self-note, does not own StateMachine, j a reference)
    explicit mainMenuState(StateMachine& sm);

    // call onEnter when mainMenuState becomes the active state, which sets up buttons and behaviors of GUI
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

    // UI buttons shown on the main menu (variablize them so they persist across frames)
    app::ui::Button playButton;       // PLAY Button - should lead to level selector
    app::ui::Button scoreboardButton; // SCOREBOARD Button - not sure where this goes yet but its on the RAD
    app::ui::Button quitButton;       // QUIT Button - Closes the Whole Stackle Program when u press this

    Font titleFont{}; // holds font type
    bool hasCustomFont = false; // to help load/free dynamic resources tmk

    // Helper function that computes and sets the button positions and sizes (base it on current window size)
    void layoutButtons();

    // Helper to style buttons (corner radius, font size, colors)
    void styleButtons();
};

#endif