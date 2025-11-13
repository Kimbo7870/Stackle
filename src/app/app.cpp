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
    stateMachine = StateMachine();
    lastFrameTime = clock::now();
};

void App::run() {
    // keep this commented for now, since Text only renders when screen is clicked
    //SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Stackle");
    InitAudioDevice();
	Music backgroundMusic = LoadMusicStream("src/resources/music/Candy Crush Soda Saga Music Extended HQ OST.mp3");
	PlayMusicStream (backgroundMusic);
    SetTextLineSpacing(16);
    SetTargetFPS(60);


    /*
        !!! We are using raylib for rendering and input handling, so refer to its documentation as needed. !!!

        Devs:
        Get yourself familiarized with the flow of App and how StateMachine works

        If you are working on an IState right now, and want to have it rendered on launch,
        just change mainMenuState to your state class name below in order to test it

        besides that, make sure to include the header at the top
        and for actual implementation, take a look at mainMenuState.cpp for reference
    */

    // push initial state only after window is created because of GetScreenWidth/Height calls
    // inside the state, which require a valid window context
    stateMachine.pushState(std::make_unique<mainMenuState>(stateMachine));

    // main while loop
    while (running && !stateMachine.empty() && !WindowShouldClose()) {
		UpdateMusicStream(backgroundMusic);
        stateMachine.applyPendingChanges();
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
    stateMachine.handleInput();
}

void App::update(float dt) {
    stateMachine.update(dt);
}

void App::render() {
    BeginDrawing();
    stateMachine.render();
    EndDrawing();
}
