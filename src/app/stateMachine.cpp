/*
 *  stateMachine.cpp
 *
 *  Created on: Nov 6, 2025
 *      Author: jyeun
 *
 *      
 *      
 */



#include "stateMachine.h"
#include <utility>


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
    if (!states.empty()) {
        states.back()->handleInput();
    }
    applyPendingChanges();
}

void StateMachine::update(float dt) {
    if (!states.empty()) {
        states.back()->update(dt);
    }
    applyPendingChanges();
}

void StateMachine::render() {
    if (!states.empty()) {
        // states.back() gets 
        states.back()->render();
    }
    applyPendingChanges();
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
