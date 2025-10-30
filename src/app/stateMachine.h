/*
 * stateMachine.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 */

#ifndef SRC_APP_STATEMACHINE_H_
#define SRC_APP_STATEMACHINE_H_
#include <memory>
#include <vector>

class IState {
public:
    virtual ~IState() = default;

    // Called once when the state becomes active (just pushed / switched to)
    virtual void onEnter() {}

    // Handle input / events
    virtual void handleInput() = 0;

    // Update game logic
    virtual void update(float dt) = 0;

    // Draw to the screen
    virtual void render() = 0;

    // Called once when the state is about to be removed / covered
    virtual void onExit() {}
};

class StateMachine {
public:
    StateMachine() = default;

    // Put a new state on top (e.g. open Pause over Game)
    void pushState(std::unique_ptr<IState> state);

    // Remove the top state (e.g. close Pause)
    void popState();

    // Replace the current state (e.g. MainMenu -> Game)
    void changeState(std::unique_ptr<IState> state);

    // Call from your main loop
    void handleInput();
    void update(float dt);
    void render();

    // Is there any state at all?
    bool empty() const { return m_states.empty(); }

private:
    std::vector<std::unique_ptr<IState>> m_states;

    // we queue operations so we don't modify the vector while iterating
    bool m_shouldPop   = false;
    bool m_shouldChange = false;
    std::unique_ptr<IState> m_pendingState;

    void applyPendingChanges();
};


#endif /* SRC_APP_STATEMACHINE_H_ */
