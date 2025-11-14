/*
 * app.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      App is where the main game loop lives inside run. Run will be call
 *      processSystemEvents, handleInput, update, and render every frame
 */

#pragma once
#include "stateMachine.h"
#include "states/mainMenuState.h"
#include "states/optionsState.h"
#include <algorithm>
#include <chrono>

class App {
public:
    App();

    void run(); // the while loop

private:
    StateMachine stateMachine;
    bool running = true;

    // timing for delta time
    using clock = std::chrono::steady_clock;
    clock::time_point lastFrameTime;

    void processSystemEvents();   // poll window / input events
    void handleInput();           // tell the current state to handle input
    void update(const float dt);        // tell the current state to update
    void render();                // tell the current state to draw
};
