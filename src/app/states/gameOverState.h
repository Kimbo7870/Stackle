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
#include "app/stateMachine.h"

class gameOverState : public IState {
public:
    gameOverState(StateMachine& sm) {}

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
};




#endif /* SRC_APP_STATES_GAMEOVERSTATE_H_ */
