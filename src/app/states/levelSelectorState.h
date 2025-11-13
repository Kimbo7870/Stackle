// levelSelectorState.h - level selector screen

// Logic :
// First, reads rc/levels/levelsList.json to get: id, name, file path for each level.
// Second, looks at progressManager (in core/progressManager.h) to determine which levels are unlocked/locked and completed.
// Third, if level is unlocked, can hover and enter, if level is locked, no hover effect
// Other UI, back arrow on top left corner
// Other note: hardcoded text uses the font in resources/font


#ifndef SRC_APP_STATES_LEVELSELECTORSTATE_H_
#define SRC_APP_STATES_LEVELSELECTORSTATE_H_

#include "app/stateMachine.h"
#include "raylib.h"

#include <string>
#include <vector>

struct LevelSelectorItem { // definition for one level entry (button thing) in the Level Selector screen 
    int id = 0;
    std::string name;
    std::string filePath;
    Rectangle rect{}; // clickable area on screen
    bool unlocked = false;
    bool completed = false;
};

class levelSelectorState : public IState {
public:
    explicit levelSelectorState(StateMachine& sm);

    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;

    std::vector<LevelSelectorItem> levels; // list that holds the level entries

    Font titleFont{};
    bool hasCustomFont = false;

    // Back button in top-left (arrow-ish)
    Rectangle backRect{}; // the clickable area
    bool backHovered = false;

    int hoveredIndex = -1; // Which level row is currently hovered (-1 = none)

    void loadLevelsFromList(); // Helper function: load levelsList.json
    void layoutLevelRects(); // Helper function: helps draw GUI/organize layout kinda stuff
};

#endif
