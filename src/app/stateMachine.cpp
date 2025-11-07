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
#include <iostream>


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
    // commented out applyPendingChanges() calls to prevent multiple calls per frame
    // this is now handled in App::run once per frame which should be totally fine
    // applyPendingChanges();
    if (!states.empty()) {
        states.back()->handleInput();
    }
}

void StateMachine::update(float dt) {
    // applyPendingChanges();
    if (!states.empty()) {
        states.back()->update(dt);
    }
}

void StateMachine::render() {
    // applyPendingChanges();
    if (!states.empty()) {
        // states.back() gets 
        states.back()->render();
    }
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
