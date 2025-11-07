/*
 * app.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      App is where the main game loop lives inside run. Run will be call
 *      processSystemEvents, handleInput, update, and render every frame
 */

#ifndef SRC_APP_APP_H_
#define SRC_APP_APP_H_

#include "stateMachine.h"
#include <memory>
#include <chrono>
#include "raylib.h"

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
    void update(float dt);        // tell the current state to update
    void render();                // tell the current state to draw
};



#endif /* SRC_APP_APP_H_ */
