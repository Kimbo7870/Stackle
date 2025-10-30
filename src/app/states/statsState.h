/*
 * statsState.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 */

#ifndef SRC_APP_STATES_STATSSTATE_H_
#define SRC_APP_STATES_STATSSTATE_H_

class statsState : public IState {
public:
    statsState(StateMachine& sm) {}

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
};



#endif /* SRC_APP_STATES_STATSSTATE_H_ */
