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
#include "states/mainMenuState.h"
#include <iostream>

static const int currentMonitor = GetCurrentMonitor();
static const int screenWidth = GetMonitorWidth(currentMonitor);
static const int screenHeight = GetMonitorHeight(currentMonitor);

App::App() {
    states = StateMachine();

    /*
        !!! We are using raylib for rendering and input handling, so refer to its documentation as needed. !!!

        Devs:
        Get yourself familiarized with the flow of App and how StateMachine works

        If you are working on an IState right now, and want to have it rendered on launch,
        just change mainMenuState to your state class name below in order to test it

        besides that, make sure to include the header at the top
        and for actual implementation, take a look at mainMenuState.cpp for reference
    */

    // change this to your desired initial state
    mainMenuState initialState = mainMenuState(states);
    states.pushState(std::make_unique<mainMenuState>(initialState));

    lastFrameTime = clock::now();
};

void App::run() {
    // keep this commented for now, since Text only renders when screen is clicked
    //SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Stackle");
    InitAudioDevice();
    SetTextLineSpacing(16);
    SetTargetFPS(60);

    // main while loop
    while (running && !states.empty() && !WindowShouldClose()) {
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

    CloseAudioDevice();
    CloseWindow();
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
    BeginDrawing();
    states.render();
    EndDrawing();
}