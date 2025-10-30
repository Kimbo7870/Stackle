/*
 * optionsState.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Opens pop up from pause menu, main menu, or level select that contains various options
 */

#ifndef SRC_APP_STATES_OPTIONSSTATE_H_
#define SRC_APP_STATES_OPTIONSSTATE_H_

class optionsState : public IState {
public:
    optionsState(StateMachine& sm) {}

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
};



#endif /* SRC_APP_STATES_OPTIONSSTATE_H_ */
