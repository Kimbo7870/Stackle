/*
 * app.h
 *
 *  Created on: Nov 6, 2025
 *      Author: jyeun
 *
 *      App is where the main game loop lives inside run. Run will be call
 *      processSystemEvents, handleInput, update, and render every frame
 */

#include "app.h"
#include "stateMachine.h"
#include <iostream>

App::App() {
    // TODO: Create game window here

    lastFrameTime = clock::now();
};

App::App() = default;

void App::run() {
    // main while loop
    while (running && !states.empty()) {
        // OS / window events
        processSystemEvents();
        
        // delta time
        auto now = clock::now();
        float dt = std::chrono::duration<float>(now - lastFrameTime).count();
        lastFrameTime = now;
        if (dt > 0.1f) dt = 0.1f;

        // game input
        handleInput();

        // update game logic
        update(dt);
        
        //draw
        render();
    }
}


void App::processSystemEvents() {

}

void App::handleInput() {
    states.handleInput();
}

void App::update(float dt) {
    states.update(dt);
}

void App::render() {
    states.render();
}