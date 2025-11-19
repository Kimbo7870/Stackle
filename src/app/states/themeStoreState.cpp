#include "app/states/themeStoreState.h"
#include "raylib.h"
#include <algorithm>

static inline void applyClassicMenuButton(app::ui::Button& b){
    b.setBackgroundColor({255,255,255, 33});
    b.setHoverColor     ({255,255,255,150});
    b.setPressedColor   ({200,200,200,180});
}
static inline void applyThemeButton(app::ui::Button& b, const Theme& th){
    b.setBackgroundColor(th.buttonBg);
    b.setHoverColor     (th.buttonHover);
    b.setPressedColor   (th.buttonPressed);
}

// Owned/Buy/Selected labels
static inline void refreshItemLabels(std::vector<themeStoreState::Item>& items, const PlayerData& pd) {
    const std::string active = pd.getSelectedTheme();
    for (auto& it : items) {
        std::string lbl;
        if (it.id == active) lbl = it.name;
        else if (pd.ownsTheme(it.id)) lbl = it.name + "  (Owned)";
        else lbl = it.name + "  (Cost: " + std::to_string(std::max(1, it.cost)) + ")";
        it.button.setLabel(lbl);
    }
}

void themeStoreState::onEnter() {
    pd.load();
    ThemeManager::setSelected(pd.getSelectedTheme());
    points.setText("Money: " + std::to_string(pd.getTotalScore()));
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);

    items.clear();

    // Layout
    const float screenW = (float)GetScreenWidth();
    const float w = 460.0f; 
    const float h = 140.0f;
    const float gapY = 18.0f;
    const float y0 = 260.0f;
    const float leftX  = screenW*0.5f - (w + 40.0f);
    const float rightX = screenW*0.5f + 40.0f;

    // Helper to add a themed button at (x,y)
    auto addItem = [&](const Theme& th, float x, float y){
        const int cost = th.cost; // edit cost in theme.cpp
        std::string label = pd.ownsTheme(th.id)
            ? (th.displayName + "  (Owned)")
            : (th.displayName + "  (Cost: " + std::to_string(cost) + ")");
        app::ui::Button btn(x, y, w, h, label, 36, [this, id=th.id, cost](){
            PlayerData cur; cur.load();
            if (id != cur.getSelectedTheme()) {
                if (!cur.ownsTheme(id)) {
                    if (cur.canAfford(cost)) {
                        cur.spendPoints(cost);
                        cur.addOwnedTheme(id);
                        cur.setSelectedTheme(id);
                        ThemeManager::setSelected(id);
                        cur.save();
                    }
                } else {
                    cur.setSelectedTheme(id);
                    ThemeManager::setSelected(id);
                    cur.save();
                }
                pd.load();
                points.setText("Money: " + std::to_string(pd.getTotalScore()));
                refreshItemLabels(items, pd);
            }
        });
        applyClassicMenuButton(btn);
        items.emplace_back(th.id, th.displayName, cost, std::move(btn));
    };

    // Left column: Classic, Purple, Black
    addItem(ThemeRegistry::get("classic"), leftX, y0 + (h + gapY) * 0);
    addItem(ThemeRegistry::get("purple"),  leftX, y0 + (h + gapY) * 1);
    addItem(ThemeRegistry::get("black"),   leftX, y0 + (h + gapY) * 2);

    // Right column: Christmas, Halloween, Minecraft
    addItem(ThemeRegistry::get("christmas"), rightX, y0 + (h + gapY) * 0);
    addItem(ThemeRegistry::get("halloween"), rightX, y0 + (h + gapY) * 1);
    addItem(ThemeRegistry::get("minecraft"), rightX, y0 + (h + gapY) * 2);

    // Apply current theme skinning (like levelSelector)
    {
        const Theme& th = ThemeManager::current();
        title.setColor(th.textPrimary);
        points.setColor(th.textPrimary);
        leftHeader.setColor(th.textPrimary);
        rightHeader.setColor(th.textPrimary);
        if (th.id == "classic") {
            applyClassicMenuButton(back);
            back.setTextColor(WHITE);
            for (auto& it : items) { applyClassicMenuButton(it.button); it.button.setTextColor(WHITE); }
        } else {
            applyThemeButton(back, th);
            back.setTextColor(th.menuButtonText);
            for (auto& it : items) { applyThemeButton(it.button, th); it.button.setTextColor(th.menuButtonText); }
        }
        _themeIdCache = th.id;
    }

    refreshItemLabels(items, pd);
}

void themeStoreState::handleInput() {
    back.update();
    const std::string active = ThemeManager::current().id;
    for (auto& it : items) {
        if (it.id == active) continue; // active theme unclickable
        it.button.update();
    }
}

void themeStoreState::update(float){
    const Theme& th = ThemeManager::current();
    if (th.id != _themeIdCache) {
        title.setColor(th.textPrimary);
        points.setColor(th.textPrimary);
        leftHeader.setColor(th.textPrimary);
        rightHeader.setColor(th.textPrimary);
        if (th.id == "classic") {
            applyClassicMenuButton(back);
            back.setTextColor(WHITE);
            for (auto& it : items) { applyClassicMenuButton(it.button); it.button.setTextColor(WHITE); }
        } else {
            applyThemeButton(back, th);
            back.setTextColor(th.menuButtonText);
            for (auto& it : items) { applyThemeButton(it.button, th); it.button.setTextColor(th.menuButtonText); }
        }
        _themeIdCache = th.id;
        refreshItemLabels(items, pd);
    }
}

void themeStoreState::render() {
    const Theme& th = ThemeManager::current();
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom);

    // Text colors follow theme every frame
    title.setColor(th.textPrimary);
    points.setColor(th.textPrimary);
    leftHeader.setColor(th.textPrimary);
    rightHeader.setColor(th.textPrimary);

    // Visually dim the active theme button
    const std::string active = th.id;
    for (auto& it : items) {
        if (it.id == active) {
            it.button.setBackgroundColor(th.buttonPressed);
            it.button.setHoverColor(th.buttonPressed);
            it.button.setPressedColor(th.buttonPressed);
            it.button.setTextColor(th.menuButtonText);
        }
    }

    title.render(titleFont);
    points.render(titleFont);
    leftHeader.render(titleFont);
    rightHeader.render(titleFont);
    back.render(titleFont);
    for (auto& it : items) it.button.render(titleFont);
}

void themeStoreState::onExit() {
    UnloadFont(titleFont);
}
