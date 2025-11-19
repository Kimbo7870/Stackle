#include "app/states/gameState.h"
#include "app/states/levelCompletedState.h"
#include "core/level.h"
#include "app/states/mainMenuState.h"
#include "core/playerData.h"
#include <algorithm>
#include "app/audio/Sound.h"

levelCompletedState::levelCompletedState(StateMachine& sm, int levelId, int levelPiecesCount, int movesMade) :
	stateMachine(sm),
    currentLevelId(levelId),
	levelPieces(levelPiecesCount),
    moves(movesMade),
    titleLabel(
    	{ GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f - 120.0f },
        "Level " + std::to_string(levelId) + " Completed!",
        80,
        WHITE,
        app::ui::TextAlignment::CENTER
	),
    nextLevelButton(
        (GetScreenWidth() - 500) / 2.0f,
        GetScreenHeight() / 2.0f + 20.0f,
        500, 100,
        "NEXT LEVEL",
        40,
        [this]() {
			int nextLevel = currentLevelId + 1;
			try {
				const Level level = Level::loadLevel(nextLevel);
                stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, nextLevel));
            } catch (...) {
                stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            }
        }
    ),
    replayButton(
        (GetScreenWidth() - 350) / 2.0f,
        GetScreenHeight() / 2.0f + 140.0f,
        350, 70,
        "REPLAY LEVEL",
        32,
        [this]() {
            try {
                const Level level = Level::loadLevel(currentLevelId);
                stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, currentLevelId));
            } catch (...) {
                stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            }
        }
    ),
    homeButton(
        (GetScreenWidth() - 350) / 2.0f,
        GetScreenHeight() / 2.0f + 230.0f,
        350, 70,
        "HOME",
        32,
        [this]() {
            stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
        }
    ),
    starIcon(),
    earnedStars(0),
	displayedMoves(0.0f),
    movesAnimTime(0.0f),
    movesAnimDuration(1.6f),
    movesFontSizeBase(50.0f),
    movesFontScale(1.0f),
    movesAnimDone(false)
{
    nextLevelButton.setBackgroundColor({50, 200, 50, 200});
    nextLevelButton.setHoverColor({70, 220, 70, 255});
    nextLevelButton.setPressedColor({30, 150, 30, 255});
}

void levelCompletedState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);
    playSound("src/resources/music/happy-message-ping-351298.mp3");
    displayedMoves = 0.0f;
    movesAnimTime = 0.0f;
    movesAnimDone = false;
    movesFontScale = 1.0f;

    starIcon.load("src/resources/icons/star.fill.png");
	
	PlayerData playerData;
	playerData.load();
	// stars shouldn't be negative so clamp to 0
	// moves can't be less than levelPieces, so stars is at most 3
	const int stars = std::max(3 - (moves - levelPieces), 0);
    earnedStars = stars;
	if (stars > playerData.getStars(currentLevelId))
		playerData.setStars(currentLevelId, stars);
	playerData.setHighestLevelUnlocked(currentLevelId + 1);
	playerData.save();
}

void levelCompletedState::handleInput() {
    nextLevelButton.update();
    replayButton.update();
    homeButton.update();
    
    if (IsKeyPressed(KEY_ESCAPE)) {
        stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
    }
}

void levelCompletedState::update(float dt) {
    /*
        Basically, what this does is:
        - increment scoreAnimTime by dt
        - compute t = scoreAnimTime / scoreAnimDuration, clamped to [0,1]
        - use an ease-out function to make counting smooth
        - update displayedScore based on eased t
        - compute targetScale for pulsing effect
        - smoothly interpolate scoreFontScale towards targetScale
    */

    if (!movesAnimDone) {
        // use dt here to progress animation
        movesAnimTime += dt;
        // divide by duration to get 0..1 and stop at 1
        float t = movesAnimTime / movesAnimDuration;
        if (t >= 1.0f) {
            t = 1.0f;
            movesAnimDone = true;
        }

        // ease-out for counting
        float ease = 1.0f - (1.0f - t) * (1.0f - t);
        displayedMoves = std::round(moves * ease);

        // make score max of 1.22x size at peak of animation
        const float amplitude = 0.22f;
        float targetScale = 1.0f + amplitude * ease;

        const float followSpeed = 12.0f;     // higher = faster follow
        float lerpFactor = std::min(1.0f, dt * followSpeed);
        movesFontScale += (targetScale - movesFontScale) * lerpFactor;
    } else {
        const float returnSpeed = 12.0f;
        // lerpFactor describes how much of the remaining distance to cover this frame 
        float lerpFactor = std::min(1.0f, dt * returnSpeed);
        movesFontScale += (1.0f - movesFontScale) * lerpFactor;

        displayedMoves = static_cast<float>(moves);
    }
}

static void drawStarWithShadow(app::ui::Icon& icon, float cx, float cy, float size, Color tint) {
    icon.setSize(size * 1.08f);
    Color shadow = { 0, 0, 0, 120 };
    icon.render(cx + size * 0.06f, cy + size * 0.08f, shadow);

    icon.setSize(size);
    icon.render(cx, cy, tint);
}

void levelCompletedState::render() {
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);

    const float centerX = GetScreenWidth() / 2.0f;
    const float starY = GetScreenHeight() / 2.0f - 230.0f;
    const float spacing = 110.0f;

    // we can use a single starIcon instead of multiple instances
    // because we just change its size and position before rendering
    // render() does not create a copy of the icon, it just uses its texture
    const Color gold = {255, 215, 0, 255};
    if (earnedStars == 3) {
        const float sideStarSize = 70.0f;
        const float centerStarSize = 115.0f;

        drawStarWithShadow(starIcon, centerX - spacing, starY, sideStarSize, gold);
        drawStarWithShadow(starIcon, centerX, starY, centerStarSize, gold);
        drawStarWithShadow(starIcon, centerX + spacing, starY, sideStarSize, gold);
    } else if (earnedStars == 2) {
        drawStarWithShadow(starIcon, centerX - spacing / 2.0f, starY, 70.0f, gold);
        drawStarWithShadow(starIcon, centerX + spacing / 2.0f, starY, 70.0f, gold);
    } else if (earnedStars == 1) {
        drawStarWithShadow(starIcon, centerX, starY, 90.0f, gold);
    }
    
    titleLabel.render(font);

    // use custom label here for animated score since what we are rendering is a bit tricky with the animation
    std::string scoreText = "Moves: " + std::to_string(static_cast<int>(displayedMoves));
    // calculate font size based on scale (set in ::update)
    float fontSize = movesFontSizeBase * movesFontScale;
    Vector2 textSize = MeasureTextEx(font, scoreText.c_str(), fontSize, 1.0f);
    Vector2 pos = { GetScreenWidth() / 2.0f - textSize.x / 2.0f, GetScreenHeight() / 2.0f - 80.0f };
    DrawTextEx(font, scoreText.c_str(), pos, fontSize, 1.0f, WHITE);

    nextLevelButton.render(font);
    replayButton.render(font);
    homeButton.render(font);
}

void levelCompletedState::onExit() {
    UnloadFont(font);
    starIcon.unload();
}
