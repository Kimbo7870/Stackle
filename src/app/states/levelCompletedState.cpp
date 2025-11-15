#include "levelCompletedState.h"

levelCompletedState::levelCompletedState(StateMachine& sm, int levelId, int finalScore)
    : stateMachine(sm),
      currentLevelId(levelId),
      score(finalScore),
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
          50,
          [this]() {
              int nextLevel = currentLevelId + 1;
                std::string levelPath = std::string("src/levels/level") 
                    + (nextLevel < 10 ? "0" : "") 
                    + std::to_string(nextLevel) 
                    + ".json";
                try {
                    const LevelData level = LevelLoader::fromFile(levelPath);
                    stateMachine.changeState(std::make_unique<GameState>(level, stateMachine, nextLevel));
                } catch (...) {
                  stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
              }
          }
      ),
      homeButton(
          (GetScreenWidth() - 400) / 2.0f,
          GetScreenHeight() / 2.0f + 150.0f,
          400, 80,
          "HOME",
          40,
          [this]() {
              stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
          }
      ),displayedScore(0.0f),
      scoreAnimTime(0.0f),
      scoreAnimDuration(1.6f),
      scoreFontSizeBase(50.0f),
      scoreFontScale(1.0f),
      scoreAnimDone(false)
{
    nextLevelButton.setBackgroundColor({50, 200, 50, 200});
    nextLevelButton.setHoverColor({70, 220, 70, 255});
    nextLevelButton.setPressedColor({30, 150, 30, 255});
}

void levelCompletedState::onEnter() {
    font = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 160, 0, 250);

    displayedScore = 0.0f;
    scoreAnimTime = 0.0f;
    scoreAnimDone = false;
    scoreFontScale = 1.0f;
}

void levelCompletedState::handleInput() {
    nextLevelButton.update();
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

    if (!scoreAnimDone) {
        // use dt here to progress animation
        scoreAnimTime += dt;
        // divide by duration to get 0..1 and stop at 1
        float t = scoreAnimTime / scoreAnimDuration;
        if (t >= 1.0f) {
            t = 1.0f;
            scoreAnimDone = true;
        }

        // ease-out for counting
        float ease = 1.0f - (1.0f - t) * (1.0f - t);
        displayedScore = std::round(score * ease);

        // make score max of 1.22x size at peak of animation
        const float amplitude = 0.22f;
        float targetScale = 1.0f + amplitude * ease;

        const float followSpeed = 12.0f;     // higher = faster follow
        float lerpFactor = std::min(1.0f, dt * followSpeed);
        scoreFontScale += (targetScale - scoreFontScale) * lerpFactor;
    } else {
        const float returnSpeed = 12.0f;
        // lerpFactor describes how much of the remaining distance to cover this frame 
        float lerpFactor = std::min(1.0f, dt * returnSpeed);
        scoreFontScale += (1.0f - scoreFontScale) * lerpFactor;

        displayedScore = static_cast<float>(score);
    }
}

void levelCompletedState::render() {
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), DARKBLUE, SKYBLUE);
    
    titleLabel.render(font);

    // use custom label here for animated score since what we are rendering is a bit tricky with the animation
    std::string scoreText = "Score: " + std::to_string(static_cast<int>(displayedScore));
    // calculate font size based on scale (set in ::update)
    float fontSize = scoreFontSizeBase * scoreFontScale;
    Vector2 textSize = MeasureTextEx(font, scoreText.c_str(), fontSize, 1.0f);
    Vector2 pos = { GetScreenWidth() / 2.0f - textSize.x / 2.0f, GetScreenHeight() / 2.0f - 80.0f };
    DrawTextEx(font, scoreText.c_str(), pos, fontSize, 1.0f, WHITE);

    nextLevelButton.render(font);
    homeButton.render(font);
}

void levelCompletedState::onExit() {
    UnloadFont(font);
}