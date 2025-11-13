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

#include "raylib.h" 
#include "states/mainMenuState.h" 

App::App() {
    // TODO: Create game window here

    InitWindow(1600, 900, "Stackle");
    SetTargetFPS(60);

    states.pushState(std::make_unique<mainMenuState>(states));

    lastFrameTime = clock::now();
};

// App::App() = default;

void App::run() {
    // main while loop
    // while (running && !states.empty()) {
    while (running) {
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
    if (WindowShouldClose()) {
        running = false;
    }

}

void App::handleInput() {
    states.handleInput();
}

void App::update(float dt) {
    states.update(dt);
}

void App::render() {
    BeginDrawing();
    ClearBackground(BLACK);
    
    states.render();
    
    EndDrawing();
}

App::~App() {
    CloseWindow();  // ← Define it here
}