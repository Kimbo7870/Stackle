#ifndef SRC_APP_STATES_LEVELCOMPLETEDSTATE_H_
#define SRC_APP_STATES_LEVELCOMPLETEDSTATE_H_

#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Icon.h"
#include "app/ui/components/Label.h"
#include "raylib.h"
#include <string>

class levelCompletedState : public IState {
public:
    levelCompletedState(StateMachine& sm, int levelId, int levelPiecesCount, int movesMade);
    // overload with precomputed scoring data
    levelCompletedState(StateMachine& sm, int levelId, int levelPiecesCount, int movesMade,
                        int movesScore, int timeScore, int firstTimeBonus, int totalScore, bool isFirstTime);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;

    // level info
    int currentLevelId;
    int levelPieces;
    int moves;

    // UI
    app::ui::Label titleLabel;
    app::ui::Button nextLevelButton;
    app::ui::Button replayButton;
    app::ui::Button homeButton;

    // stars
    app::ui::Icon starIcon;
    int earnedStars;

    // "Moves: X" animation
    float displayedMoves;
    float movesAnimTime;
    float movesAnimDuration;
    float movesFontSizeBase;
    float movesFontScale;
    bool  movesAnimDone;

    Font font;

    // tools for curr track
    int  _movesScore = 0;
    int  _timeScore = 0;
    int  _firstTimeBonus = 0;
    int  _finalTotal = 0;
    bool _isFirstTime = false;

    int   _displayedScore = 0; // what we draw in "Score: N"
    int   _scorePhase = 0;// 0: ->moves, 1: pause, 2: ->moves+time, 3: pause, 4: ->final, 5: done
    float _scorePhaseTime = 0;

    // animated overlay for scoring feedback
    std::string _overlayText;   // "+5 (move bonus - first time)"
    float       _overlayAlpha = 0.0f; // 1 -> 0 during the 1s count
    bool        _overlayVisible = false;
    bool        _phaseJustStarted = true;
};

#endif  // SRC_APP_STATES_LEVELCOMPLETEDSTATE_H_
