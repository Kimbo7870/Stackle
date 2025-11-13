// filepath: src/app/states/mainMenuState.cpp
#include "mainMenuState.h"
#include "raylib.h" // library that draws + hanldes inputs

#include <cstring> // for font

#include "app/states/gameState.h" // for the Game State
#include "app/states/levelSelectorState.h" // for the Level Selector State
#include "core/level.h" // for LevelData + LevelLoader
#include "core/progressManager.h" // level completion/unlocking

#include <memory> // for std::make_unique

// #include "app/states/optionsState.h"
// #include "app/states/statsState.h"
// #include <memory>



// // Initialize real quick
mainMenuState::mainMenuState(StateMachine& sm):stateMachine(sm),
      // Note: bellow are 'temporary' sizes for buttons. layoutButtons() overwrites these values once window comes alive
      playButton(0.0f, 0.0f, 240.0f, 60.0f, "PLAY"),
      scoreboardButton(0.0f, 0.0f, 240.0f, 60.0f, "SCOREBOARD"),
      quitButton(0.0f, 0.0f, 240.0f, 60.0f, "QUIT")
{}


// onEnter - mainMenuState becomes the active state
void mainMenuState::onEnter() {
    // P1: compute positions/sizes for buttons
    layoutButtons();

    // P2: Then apply styling (colors, corner radius, font sizes)
    styleButtons();

    // P3: Load in font
    titleFont = LoadFontEx("src/resources/fonts/MontserratStackleTitle.ttf", 72, nullptr, 0); // Title font is : Montserrat Extra Bold
    // If font fails to fetch
    if (titleFont.texture.id != 0) {
        hasCustomFont = true;
    } else {
        hasCustomFont = false;
        TraceLog(LOG_WARNING, "Failed to load custom font, using default");
    }


    // P4: Logic for each individual button press

    // Button::setOnClick stores a callback; Button::update() will call it after a full click.

    playButton.setOnClick([this]() {
        // PLAYBUTTON LOGIC (depends on if level 1 is completed or not), explanation
        // If level 1 hasn't been completed, pressing PLAY sends you to the level 1 game state
        // If level 1 has been completed, pressing PLAY sends you to the Level Selector screen
        auto& progress = ProgressManager::getInstance(); // get info on how many levels have been completed

        const int highestUnlocked = progress.getHighestUnlockedLevel();
        const bool level1Completed = progress.isLevelCompleted(1);

        if (highestUnlocked == 1 && !level1Completed) {
            // Fresh start --> go to Game State (for level one which loads exampleLevel.json)
            LevelData level = LevelLoader::fromFile("src/levels/exampleLevel.json");
            stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, 1));
        } else {
            // At least one level completed OR multiple levels unlocked -> go to Level Selector State
            stateMachine.changeState(std::make_unique<levelSelectorState>(stateMachine));
        }
    });

    scoreboardButton.setOnClick([this]() {
        // not implemented yet but when you implement a Scoreboard/Stats state
        // push it on top of the stack like `stateMachine.pushState(std::make_unique<statsState>(stateMachine));`
    });

    quitButton.setOnClick([]() {
        // CloseWindow() closes Stackle window, connects to App.cpp (processSystemEvents() function), WindowShouldClose() function in App.cpp becomes true which closes the window
        CloseWindow();
    });
}




// layoutButtons - computes and sets the button positions and sizes
void mainMenuState::layoutButtons() {
    // uses raylib functions (GetScreenWidth() and GetScreenHeight()) which retrieves current size of game window  # also, cast to float
    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());

    // Define button size
    const float buttonWidth  = 400.0f;
    const float buttonHeight = 70.0f;
    const float spacing      = 20.0f; // Gap between buttons

    // x - horizontal center position of where to place button
    const float x = (screenW - buttonWidth) * 0.5f;

    // Logic to stack 3 buttons (PLAY, SCOREBOARD, QUIT.)
    // totalHeight - height from top to bot of the three buttons
    const float totalHeight = 3.0f * buttonHeight + 2.0f * spacing; // 3.0f buttons + 2.0f gaps

    float startY = (screenH - totalHeight) * 0.5f + 40.0f; // startY - center buttons vertically + inch down a bit (because need room for Title Text). # note: ig think like position: absolute

    // y - pixel position to place the PLAY button top
    float y = startY;

    playButton.setPosition(x, y); // PLAY button
    playButton.setSize(buttonWidth, buttonHeight);

    // Move 'y' down for next button.
    y += buttonHeight + spacing;  
    scoreboardButton.setPosition(x, y);   // SCOREBOARD button
    scoreboardButton.setSize(buttonWidth, buttonHeight);

    y += buttonHeight + spacing; 
    quitButton.setPosition(x, y); // QUIT button
    quitButton.setSize(buttonWidth, buttonHeight);
}

// styling buttons helper function
void mainMenuState::styleButtons() {

    // round button corners - border-radius
    playButton.setCornerRadius(28.0f);
    scoreboardButton.setCornerRadius(28.0f);
    quitButton.setCornerRadius(28.0f);

    // set button text font size - font-size
    playButton.setFontSize(40);
    scoreboardButton.setFontSize(40);
    quitButton.setFontSize(40);

    // centering button inside button box
    playButton.setTextAlignment(app::ui::TextAlignment::CENTER);
    scoreboardButton.setTextAlignment(app::ui::TextAlignment::CENTER);
    quitButton.setTextAlignment(app::ui::TextAlignment::CENTER);

    // Color is a struct from raylib: { red, green, blue, alpha }      # 0..255.
    Color bg   = { 255, 255, 255, 40 };   // idle button state - almost transparent white
    Color hov  = { 255, 255, 255, 110 };  // hover - less transparent white
    Color down = { 230, 240, 255, 180 };  // pressed - slight tint
    Color txt  = { 255, 255, 255, 255 };  // button text color - solid white

    // Apply the styles above to each button.
    playButton.setBackgroundColor(bg);
    playButton.setHoverColor(hov);
    playButton.setPressedColor(down);
    playButton.setTextColor(txt);

    scoreboardButton.setBackgroundColor(bg);
    scoreboardButton.setHoverColor(hov);
    scoreboardButton.setPressedColor(down);
    scoreboardButton.setTextColor(txt);

    quitButton.setBackgroundColor(bg);
    quitButton.setHoverColor(hov);
    quitButton.setPressedColor(down);
    quitButton.setTextColor(txt);
}



////////// Below are called "per-frame" functions bc called every frame ////////////

void mainMenuState::handleInput() {

    // every frame: forward `update()` to each button
    // because each Button knows how to:
    //  - Check the mouse position
    //  - Track whether it's hovered or pressed
    //  - Call its onClick() callback upon player click

    playButton.update();
    scoreboardButton.update();
    quitButton.update();
}

void mainMenuState::update(float dt) { // dt - the number of seconds since the last frame
    // not implemented yet

    (void)dt; // "unused parameter" warning happens if I don't do anything, which is annoying
}


// render - drawing main menu GUI
void mainMenuState::render() {

    // P1 - draw light-blueish background gradient

    Color topColor    = { 190, 225, 255, 255 }; // light blue
    Color bottomColor = { 130, 175, 255, 255 }; // a bit darker blue

    // fill window w/ vertical gradient
    DrawRectangleGradientV(
        // top left
        0, // x pos
        0, // y pos

        // bot right
        GetScreenWidth(),
        GetScreenHeight(),

        topColor, // color at the top
        bottomColor // color at the bottom
    );

    // P2 - draw title text
    const char* title = "STACKLE";
    const char* subtitle = "THE BLOCK GAME";

    int titleFontSize = 96;     // Big font for "STACKLE"
    int subtitleFontSize = 32;  // Smaller font for "THE BLOCK GAME"

    Font fontToUse = hasCustomFont ? titleFont : GetFontDefault(); // use Montserrat if loaded, otherwise, use default raylib font
    float spacing = 0.0f; // spacing 0 for now, can adjust later, controls spacing between each letter


    // titleWidth - pixel width of text text(MeasureTextEx function calcu;ates this)
    // Drawing "STACKLE"
    Vector2 titleSize = MeasureTextEx(fontToUse, title, static_cast<float>(titleFontSize), spacing);
    int titleX = (GetScreenWidth() - static_cast<int>(titleSize.x)) / 2; // Center horizontally
    int titleY     = 160;                                   // Fixed distance from top


    // Draw shadow for "STACKLE" first
    Color shadowColor = { 0, 0, 0, 60 }; // black with some transparency
    Vector2 shadowPos{
        static_cast<float>(titleX) + 3.0f,  // +3 pixels to the right
        static_cast<float>(titleY) + 3.0f   // +3 pixels down
    };

    // Draw shadow for "STACKLE"
    DrawTextEx(fontToUse, title, shadowPos, static_cast<float>(titleFontSize), spacing, shadowColor);

    // Draw "STACKLE" in white
    DrawTextEx(fontToUse, title, { static_cast<float>(titleX), static_cast<float>(titleY) }, static_cast<float>(titleFontSize), spacing, WHITE);

    // Subtitle centered under "STACKLE" text.
    Vector2 subtitleSize = MeasureTextEx(fontToUse, subtitle, static_cast<float>(subtitleFontSize), spacing);
    int subtitleX = (GetScreenWidth() - static_cast<int>(subtitleSize.x)) / 2;
    int subtitleY     = titleY + titleFontSize + 10; // gap

    // DrawText(subtitle, subtitleX, subtitleY, subtitleFontSize, WHITE); // Draw "THE BLOCK GAME" in white (commented out bc looks a bit thin)
    DrawTextEx(fontToUse, subtitle, { static_cast<float>(subtitleX), static_cast<float>(subtitleY) }, static_cast<float>(subtitleFontSize), spacing, WHITE);

    // Drawing the PLAY, SCOREBOARD, and QUIZ buttons
    playButton.render();
    scoreboardButton.render();
    quitButton.render();
}



void mainMenuState::onExit() {
    // Called when leaving the main menu
    // Space to free dynamic resources
    if (hasCustomFont) {
        UnloadFont(titleFont);
        hasCustomFont = false;
    }
}