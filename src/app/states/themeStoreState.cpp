// NEW CODE //
#include "app/states/themeStoreState.h"
#include "raylib.h"
#include <algorithm>  /// std::max

static inline void applyClassicMenuButton(app::ui::Button& b){                 ///
    b.setBackgroundColor({255,255,255, 33});                                   ///
    b.setHoverColor     ({255,255,255,150});                                   ///
    b.setPressedColor   ({200,200,200,180});                                   ///
} ///

// helper to rebuild labels after buy/select ///////////////////////////////////
static inline void refreshItemLabels(std::vector<themeStoreState::Item>& items, const PlayerData& pd) { ///
    for (auto& it : items) {                                                     ///
        std::string lbl;                                                         ///
        if (pd.ownsTheme(it.id)) lbl = it.name + "  (Owned)";                    ///
        else lbl = it.name + "  (Buy: " + std::to_string(std::max(1, it.cost)) + ")"; ///
        it.button.setLabel(lbl);                                                 ///
    }                                                                            ///
} ///

void themeStoreState::onEnter() {
    pd.load();                                                                  ///
    ThemeManager::setSelected(pd.getSelectedTheme());                           ///
    points.setText("Points: " + std::to_string(pd.getTotalScore()));            ///

    // Build a vertical list of all themes, all cost = 1 for now                ///
    items.clear();                                                              ///
    const auto& all = ThemeRegistry::all();                                     ///
    const float w = 540, h = 70;                                                ///
    float y = 240.0f;                                                           ///
    for (const auto& th : all) {                                                ///
        const int cost = 1;                                                     ///
        std::string label = pd.ownsTheme(th.id)                                  ///
            ? (th.displayName + "  (Owned)")                                     ///
            : (th.displayName + "  (Buy: " + std::to_string(cost) + ")");       ///

        // Build the button first, with a safe lambda that doesn't reference a temp Item
        app::ui::Button btn(                                                     ///
            (GetScreenWidth() - w)/2.0f, y, w, h, label, 30,                    ///
            [this, id=th.id, cost](){                                            ///
                PlayerData cur; cur.load();                                      ///
                if (!cur.ownsTheme(id)) {                                        ///
                    if (cur.canAfford(cost)) {                                   ///
                        cur.spendPoints(cost);                                    ///
                        cur.addOwnedTheme(id);                                    ///
                        cur.setSelectedTheme(id);                                 ///
                        ThemeManager::setSelected(id);                            ///
                        cur.save();                                               ///
                    }                                                            ///
                } else {                                                         ///
                    cur.setSelectedTheme(id);                                     ///
                    ThemeManager::setSelected(id);                                ///
                    cur.save();                                                   ///
                }                                                                 ///
                // Pull fresh state into this screen and refresh UI
                pd.load();                                                        ///
                points.setText("Points: " + std::to_string(pd.getTotalScore()));  ///
                refreshItemLabels(items, pd);                                     ///
            }                                                                     ///
        );                                                                        ///
        applyClassicMenuButton(btn);                                              ///
        items.emplace_back(th.id, th.displayName, cost, std::move(btn));         ///
        y += h + 16.0f;                                                           ///
    }

    applyClassicMenuButton(back);                                                ///
}

void themeStoreState::handleInput() {
    back.update();                                                               ///
    for (auto& it : items) it.button.update();                                   ///
}

void themeStoreState::update(float){}

void themeStoreState::render() {
    // Background uses currently selected theme                                  ///
    const Theme& th = ThemeManager::current();                                   ///
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom); ///

    title.render(GetFontDefault());                                              ///
    points.render(GetFontDefault());                                             ///
    back.render(GetFontDefault());                                               ///
    for (auto& it : items) it.button.render(GetFontDefault());                   ///
}

void themeStoreState::onExit() {}
