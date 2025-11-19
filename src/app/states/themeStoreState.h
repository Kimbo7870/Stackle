// NEW CODE //
#pragma once
#include "app/stateMachine.h"
#include "app/ui/components/Button.h"
#include "app/ui/components/Label.h"
#include "app/ui/components/Icon.h"
#include "core/playerData.h"
#include "core/theme.h"
#include "app/ui/components/ThemeManager.h"
#include <vector>
#include <string>
#include <utility>

class themeStoreState : public IState {
public:
    // ⬇️ Make Item public so .cpp helpers can name it
    struct Item {
        std::string id;
        std::string name;
        int cost;
        app::ui::Button button;

        Item(std::string id_, std::string name_, int cost_, app::ui::Button&& btn)
        : id(std::move(id_)), name(std::move(name_)), cost(cost_), button(std::move(btn)) {}
        Item(Item&&) = default;
        Item& operator=(Item&&) = default;
        Item(const Item&) = delete;
        Item& operator=(const Item&) = delete;
    };

    explicit themeStoreState(StateMachine& sm) : stateMachine(sm) {}
    void onEnter() override;
    void handleInput() override;
    void update(float dt) override;
    void render() override;
    void onExit() override;

private:
    StateMachine& stateMachine;
    PlayerData pd;
    std::vector<Item> items;

    app::ui::Label title{ { (float)(GetScreenWidth()/2), 100.0f }, "THEMES", 80, WHITE, app::ui::TextAlignment::CENTER };
    app::ui::Label points{ { (float)(GetScreenWidth()/2), 160.0f }, "Points: 0", 36, WHITE, app::ui::TextAlignment::CENTER };
    app::ui::Button back{ 20, 20, 160, 60, "BACK", 28, [this](){ stateMachine.popState(); } };
};
