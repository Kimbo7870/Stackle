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
#include "../stateMachine.h"
#include "../ui/components/Label.h"
#include "../ui/components/Button.h"
#include "../ui/components/Slider.h"
#include "raylib.h"

class optionsState : public IState {
public:
    optionsState(StateMachine& sm);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;
    Font font;
    app::ui::Label titleLabel;
    app::ui::Button backButton;

    app::ui::Slider volumeSlider;
};



#endif /* SRC_APP_STATES_OPTIONSSTATE_H_ */
