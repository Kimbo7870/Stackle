/*
 * gameOverState.h
 *
 *  Created on: Oct 21, 2025
 *      Author:
 *
 *      Pop-up after game is finished, includes score, main menu button, next level / retry buttons
 *
 */

#ifndef SRC_APP_STATES_GAMEOVERSTATE_H_
#define SRC_APP_STATES_GAMEOVERSTATE_H_

#include "raylib.h"
#include "../stateMachine.h"
#include "../ui/components/Label.h"
#include "../ui/components/Button.h"
#include "gameState.h"
#include "mainMenuState.h"
#include "../../core/level.h"
#include <string>

class gameOverState : public IState {
public:
    gameOverState(StateMachine& sm, int levelId, int finalScore);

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

    app::ui::Label titleLabel;
    app::ui::Button nextLevelButton;
    app::ui::Button retryButton;
    app::ui::Button homeButton;

    void restartLevel();
    void goToNextLevel();
    void goToMainMenu();
    std::string buildLevelPath(int levelId) const;
};




#endif /* SRC_APP_STATES_GAMEOVERSTATE_H_ */
