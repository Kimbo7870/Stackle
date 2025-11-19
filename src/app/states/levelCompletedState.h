#pragma once
#include "app/stateMachine.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Button.h"

class levelCompletedState : public IState {
public:
    levelCompletedState(StateMachine& sm, int levelId, int levelPiecesCount, int movesMade);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;
    Font font;
    
    int currentLevelId;
    int levelPieces;
    int moves;

    float displayedMoves;        // current displayed (animated) moves value
    float movesAnimTime;         // elapsed time of animation
    float movesAnimDuration;     // total duration for counting animation
    float movesFontSizeBase;     // base font size for moves text
    float movesFontScale;        // current scale multiplier for the moves (pulsing)
    bool movesAnimDone;
    
    app::ui::Label titleLabel;
    app::ui::Button nextLevelButton;
    app::ui::Button replayButton;
    app::ui::Button homeButton;

    app::ui::Icon starIcon;
    int earnedStars;
};
