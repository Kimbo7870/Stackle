/*
 * levelCompletedState.cpp
 *
 *  Author: Jan Schweikert
 *
 *      Implementation of the level completion state. 
 *          -Handles score calculations, animations, star displays, and state transitions for replaying or advancing to the next level.
 */

#include "app/states/gameState.h"
#include "app/states/levelCompletedState.h"
#include "core/level.h"
#include "app/states/mainMenuState.h"
#include "core/playerData.h"
#include <algorithm>
#include <cmath>
#include "app/audio/Sound.h"
#include "app/ui/components/ThemeManager.h"
#include "app/ui/components/ThemeStyles.h"
#include "core/theme.h"

static inline void applyButtonTheme(app::ui::Button& b, const Theme& th){
    b.setBackgroundColor(th.buttonBg); b.setHoverColor(th.buttonHover); b.setPressedColor(th.buttonPressed);
}

levelCompletedState::levelCompletedState(StateMachine& sm, int levelId, int levelPiecesCount, int movesMade) :
	stateMachine(sm),
    currentLevelId(levelId),
	levelPieces(levelPiecesCount),
    moves(movesMade),
    titleLabel(
    	{ GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f - 180.0f },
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

// ctor with scoring breakdown parameters
levelCompletedState::levelCompletedState(StateMachine& sm, int levelId, int levelPiecesCount, int movesMade,
                                         int movesScore, int timeScore, int firstTimeBonus, int totalScore, bool isFirstTime)
: levelCompletedState(sm, levelId, levelPiecesCount, movesMade)
{
    _movesScore = movesScore;
    _timeScore = timeScore;
    _firstTimeBonus = firstTimeBonus;
    _finalTotal = totalScore;
    _isFirstTime = isFirstTime;
    _displayedScore = 0;
    _scorePhase = 0;
    _scorePhaseTime = 0.0f;
    _overlayText.clear();
    _overlayAlpha = 0.0f;
    _overlayVisible = false;
    _phaseJustStarted = true;
}

void levelCompletedState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);
    playSound("src/resources/music/happy-message-ping-351298.mp3");
    displayedMoves = 0.0f;
    movesAnimTime = 0.0f;
    movesAnimDone = false;
    movesFontScale = 1.0f;

    starIcon.load("src/resources/icons/star.fill.png");

    // const Theme& th = ThemeManager::current();
    // if (!th.primaryIconPath.empty()) { starIcon.unload(); starIcon.load(th.primaryIconPath.c_str()); }

    // applyButtonTheme(nextLevelButton, th);
    // applyButtonTheme(replayButton, th);
    // applyButtonTheme(homeButton, th);

    const Theme& th = ThemeManager::current();
    if (th.id == "classic") {                          // original green action for NEXT LEVEL only
        nextLevelButton.setBackgroundColor({50,200,50,200});
        nextLevelButton.setHoverColor     ({70,220,70,255});
        nextLevelButton.setPressedColor   ({30,150,30,255});
        // Replay/Home keep Classic’s white buttons from theme.cpp
    } else {
        // Non-classic themes: use their palette for all buttons (if desired)
        nextLevelButton.setBackgroundColor(th.buttonBg);
        nextLevelButton.setHoverColor     (th.buttonHover);
        nextLevelButton.setPressedColor   (th.buttonPressed);
        replayButton.setBackgroundColor   (th.buttonBg);
        replayButton.setHoverColor        (th.buttonHover);
        replayButton.setPressedColor      (th.buttonPressed);
        homeButton.setBackgroundColor     (th.buttonBg);
        homeButton.setHoverColor          (th.buttonHover);
        homeButton.setPressedColor        (th.buttonPressed);
    }

    // theme text colors for title and buttons
    titleLabel.setColor(th.levelCompletedText);
    nextLevelButton.setTextColor(th.uiButtonText);
    replayButton.setTextColor   (th.uiButtonText);
    homeButton.setTextColor     (th.uiButtonText);
	
	PlayerData playerData;
	playerData.load();
	// stars shouldn't be negative so clamp to 0
	// moves can't be less than levelPieces, so stars is at most 3
	const int stars = std::max(3 - (moves - levelPieces), 0);
    earnedStars = stars;
	if (stars > playerData.getStars(currentLevelId))
		playerData.setStars(currentLevelId, stars);
	playerData.setHighestLevelUnlocked(currentLevelId + 1);

    // persist score and first-time completion
    playerData.addScore(_finalTotal);
    if (_isFirstTime)
        playerData.setLevelCompleted(currentLevelId, true);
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

    // score count-up state machine with overlay
    const float COUNT_TIME = 1.0f;
    const float PAUSE_TIME = 0.3f;
    _scorePhaseTime += dt;

    auto beginOverlay = [&](const std::string& txt){
        _overlayText   = txt;
        _overlayVisible = true;
        _overlayAlpha   = 1.0f;
    };
    auto endOverlay = [&](){ _overlayVisible = false; _overlayAlpha = 0.0f; };

    auto advance = [&](){
        _scorePhase++;
        _scorePhaseTime = 0.0f;
        _phaseJustStarted = true; 
    };

        switch (_scorePhase) {
        case 0: { // 0 -> movesScore
            if (_phaseJustStarted) {
                std::string extra = _isFirstTime ? " - first time" : "";
                beginOverlay("+" + std::to_string(_movesScore) + " (move bonus" + extra + ")");
                _phaseJustStarted = false;
            }
            float t = std::min(1.0f, _scorePhaseTime / COUNT_TIME);
            _displayedScore = (int)std::round(_movesScore * t);
            _overlayAlpha = std::max(0.0f, 1.0f - t);
            if (t >= 1.0f) { endOverlay(); advance(); }
        } break;

        // pause between moves and time
        case 1: { // pause between moves and time
            if (_scorePhaseTime >= PAUSE_TIME) advance();
        } break;

        case 2: { // moves -> moves + time
            if (_phaseJustStarted) {
                std::string extra = _isFirstTime ? " - first time" : "";
                beginOverlay("+" + std::to_string(_timeScore) + " (time bonus" + extra + ")");
                _phaseJustStarted = false;
            }
            int start = _movesScore;
            int target = _movesScore + _timeScore;
            float t = std::min(1.0f, _scorePhaseTime / COUNT_TIME);
            _displayedScore = start + (int)std::round((target - start) * t);
            _overlayAlpha = std::max(0.0f, 1.0f - t);
            if (t >= 1.0f) { endOverlay(); advance(); }
        } break;

        // pause between time and first-win
        case 3: { // pause between time and first-win
            if (_scorePhaseTime >= PAUSE_TIME) advance();
        } break;

        case 4: { // time -> final (+ first win bonus if any)
            if (!_isFirstTime) {
                _displayedScore = _movesScore + _timeScore;
                advance();
                break;
            }
            if (_phaseJustStarted) {
                beginOverlay("+" + std::to_string(_firstTimeBonus) + " (first win bonus)");
                _phaseJustStarted = false;
            }
            int start = _movesScore + _timeScore;
            int target = _finalTotal;
            float t = std::min(1.0f, _scorePhaseTime / COUNT_TIME);
            _displayedScore = start + (int)std::round((target - start) * t);
            _overlayAlpha = std::max(0.0f, 1.0f - t);
            if (t >= 1.0f) { endOverlay(); advance(); }
        } break;

        default: break;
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
    const Theme& th = ThemeManager::current();
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom); //EEE
    // DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);

    const float centerX = GetScreenWidth() / 2.0f;
    const float starY = GetScreenHeight() / 2.0f - 280.0f;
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
    Vector2 pos = { GetScreenWidth() / 2.0f - textSize.x / 2.0f, GetScreenHeight() / 2.0f - 120.0f };
    DrawTextEx(font, scoreText.c_str(), pos, fontSize, 1.0f, th.levelCompletedText);

    // score line below "Moves"
    std::string totalStr = "Money gained: " + std::to_string(_displayedScore);
    Vector2 sSize = MeasureTextEx(font, totalStr.c_str(), 40.0f, 1.0f);
    Vector2 sPos  = { GetScreenWidth()/2.0f - sSize.x/2.0f, pos.y + 52.0f };
    DrawTextEx(font, totalStr.c_str(), sPos, 40.0f, 1.0f, th.levelCompletedText);

    // green overlay text beside score
    if (_overlayVisible) {
        std::string delta = _overlayText;
        Vector2 dSize = MeasureTextEx(font, delta.c_str(), 28.0f, 1.0f);
        Vector2 dPos  = { sPos.x + sSize.x + 12.0f, sPos.y + 7.0f };
        unsigned char alpha = (unsigned char)std::round(255.0f * std::max(0.0f, std::min(1.0f, _overlayAlpha)));
        Color green = { 0, 255, 0, alpha };
        DrawTextEx(font, delta.c_str(), dPos, 28.0f, 1.0f, green);
    }

    nextLevelButton.render(font);
    replayButton.render(font);
    homeButton.render(font);
}

void levelCompletedState::onExit() {
    UnloadFont(font);
    starIcon.unload();
}
