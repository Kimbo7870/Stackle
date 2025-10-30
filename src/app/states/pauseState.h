/*
 * pauseState.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      Opens pop up that contains restart, options, exit to menu, resume
 */

#ifndef SRC_APP_STATES_PAUSESTATE_H_
#define SRC_APP_STATES_PAUSESTATE_H_

class pauseState : public IState {
public:
    pauseState(StateMachine& sm) {}

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
};



#endif /* SRC_APP_STATES_PAUSESTATE_H_ */
