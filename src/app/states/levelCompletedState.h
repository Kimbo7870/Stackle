#pragma once
#include "../stateMachine.h"
#include "../ui/components/Label.h"
#include "../ui/components/Button.h"

class levelCompletedState : public IState {
public:
    levelCompletedState(StateMachine& sm, int levelId, int finalScore);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;
    Font font;
    
    int currentLevelId;
    int score;

    float displayedScore;        // current displayed (animated) score value
    float scoreAnimTime;         // elapsed time of animation
    float scoreAnimDuration;     // total duration for counting animation
    float scoreFontSizeBase;     // base font size for score text
    float scoreFontScale;        // current scale multiplier for the score (pulsing)
    bool scoreAnimDone;
    
    app::ui::Label titleLabel;
    app::ui::Button nextLevelButton;
    app::ui::Button homeButton;
};
