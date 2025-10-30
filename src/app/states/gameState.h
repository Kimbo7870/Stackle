/*
 * gameState.h
 *
 *  Created on: Oct 21, 2025
 *      Author:
 *
 *      Main game loop, coordinates board logic, inputs, scoring, etc
 */

#ifndef SRC_APP_STATES_GAMESTATE_H_
#define SRC_APP_STATES_GAMESTATE_H_
#include "app/stateMachine.h"
#include "core/board.h"

class GameState : public IState {
	Board gameBoard;
public:
	GameState(const LevelData& level) : gameBoard(level) {}

	void handleInput() {
		// drag and drop logic
	}
};

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
};


#endif /* SRC_APP_STATES_GAMESTATE_H_ */
