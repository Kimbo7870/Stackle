/*
 * app.cpp
 *
 *  Author:
 *
 *      Implementation of the main application class and game loop.
 */

#include "app.h"
#include "raylib.h"
#include "app/states/optionsState.h"
#include "app/states/mainMenuState.h"
#include "core/playerData.h"

static const int currentMonitor = GetCurrentMonitor();
static const int screenWidth = GetMonitorWidth(currentMonitor);
static const int screenHeight = GetMonitorHeight(currentMonitor);

App::App() {
    stateMachine = StateMachine();
    lastFrameTime = clock::now();
};

void App::run() {
    // keep this commented for now, since Text only renders when screen is clicked
    // SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    SetConfigFlags(FLAG_MSAA_4X_HINT);
	// disable default ESCAPE-key quit behaviour

    PlayerData savedData;
    savedData.load();
    optionsState::musicVolume = savedData.getMusicVolume();
    optionsState::sfxVolume = savedData.getSfxVolume();

    InitWindow(screenWidth, screenHeight, "Stackle");
    SetExitKey(KEY_NULL);

    InitAudioDevice();
    SetAudioStreamBufferSizeDefault(8000);

    SetTextLineSpacing(16);
    SetTargetFPS(60);

	const auto backgroundMusic = LoadMusicStream("src/resources/music/Candy Crush Soda Saga Music Extended HQ OST.mp3");
	if (backgroundMusic.stream.buffer != nullptr) {
	    PlayMusicStream(backgroundMusic);
    }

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
        stateMachine.applyPendingChanges();

        // OS / window events
        processSystemEvents();
        
		// load the next bit of the BGM file
		if (backgroundMusic.stream.buffer != nullptr) {
		    UpdateMusicStream(backgroundMusic);
            SetMusicVolume(backgroundMusic, optionsState::musicVolume);
        }

        // Calculate delta time
        const auto now = clock::now();
        // Clamp max dt to 0.1s to avoid large steps
        const float dt = std::min(
			std::chrono::duration<float>(now - lastFrameTime).count(),
			0.1f
		);
        lastFrameTime = now;

        // game input
        handleInput();

        // update game logic
        update(dt);
        
        // draw
        render();
    }

    if (backgroundMusic.stream.buffer != nullptr) {
        UnloadMusicStream(backgroundMusic);
    }
    CloseAudioDevice();
    CloseWindow();
}


void App::processSystemEvents() {

}

void App::handleInput() {
    if (IsKeyPressed(KEY_F11) || IsKeyPressed(KEY_F)) {
        ToggleFullscreen();
    }

    stateMachine.handleInput();
}

void App::update(const float dt) {
    stateMachine.update(dt);
}

void App::render() {
    BeginDrawing();
    ClearBackground(BLACK);
    stateMachine.render();
    EndDrawing();
}
