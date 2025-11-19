/*
 * stateMachine.cpp
 *
 *  Author:
 *
 *      Implementation of state machine functionality.
 */

#include "stateMachine.h"
#include <utility> // for std::move

void StateMachine::pushState(std::unique_ptr<IState> state) {
    states.push_back(std::move(state));
    states.back()->onEnter();
}

void StateMachine::popState() {
    shouldPop = true;
}

void StateMachine::changeState(std::unique_ptr<IState> state) {
    pendingState = std::move(state);
    shouldChange = true;
}

void StateMachine::handleInput() {
    // Pending changes are applied once in App::run()
    if (!states.empty())
        states.back()->handleInput();
}

void StateMachine::update(const float dt) {
    if (!states.empty())
        states.back()->update(dt);
}

void StateMachine::render() {
    if (!states.empty())
        states.back()->render();
}

void StateMachine::applyPendingChanges() {
    if (shouldPop) {
        if (!states.empty()) {
            states.back()->onExit();
            states.pop_back();
        }
        shouldPop = false;
    }

    if (shouldChange) {
        if (!states.empty()) {
            states.back()->onExit();
            states.pop_back();
        }
        if (pendingState) {
            states.push_back(std::move(pendingState));
            states.back()->onEnter();
        }
        shouldChange = false;
    }
}
