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
	StateMachine& stateMachine;
	Board gameBoard;
public:
	GameState(const LevelData& level, StateMachine& stateMachineInstance) :
		gameBoard(level), stateMachine(stateMachineInstance) { }

	void handleInput() override {
		// drag and drop logic
	}

	void update(float dt) override {
		
	}

	void render() override {
		
	}
};

#endif /* SRC_APP_STATES_GAMESTATE_H_ */
