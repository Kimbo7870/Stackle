/*
 * statsState.h
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Displays player statistics: name, best score, level progress, currency, and level stars
 */

#ifndef SRC_APP_STATES_STATSSTATE_H_
#define SRC_APP_STATES_STATSSTATE_H_

#include "../stateMachine.h"
#include "../ui/components/Label.h"
#include "../ui/components/Button.h"
#include "raylib.h"
#include "core/saveData.h"

class statsState : public IState {
public:
    statsState(StateMachine& sm);

    void onEnter() override;

    void handleInput() override;

    void update(float dt) override;

    void render() override;

    void onExit() override;

private:
    StateMachine& stateMachine;
    
    // UI Components
    Font titleFont;
    Font statsFont;
    app::ui::Label titleLabel;
    app::ui::Button backButton;
    
    // Player data (would ideally be passed from global game state)
    SaveData playerStats;
};



#endif /* SRC_APP_STATES_STATSSTATE_H_ */
