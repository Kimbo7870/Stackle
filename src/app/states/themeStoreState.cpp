/*
 * themeStoreState.cpp
 *
 *  Author:
 *
 *      Implementation of the theme store state. Manages theme display, purchase logic, and player currency updates.
 */

#include "app/states/themeStoreState.h"
#include "app/states/mainMenuState.h"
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
// disabled look
static inline void applyDisabledButton(app::ui::Button& b){
    b.setBackgroundColor({100,100,100,140});
    b.setHoverColor     ({100,100,100,140});
    b.setPressedColor   ({90,90,90,140});
    b.setTextColor      ({200,200,200,220});
}

// Owned/Buy/Selected labels
static inline void refreshItemLabels(std::vector<themeStoreState::Item>& items, const PlayerData& pd) {
    const std::string active = pd.getSelectedTheme();
    for (auto& it : items) {
        std::string lbl;
        if (it.id == active) lbl = it.name + " (Selected)";
        else if (pd.ownsTheme(it.id)) lbl = it.name + "  (Owned)";
        else lbl = it.name + "  (Cost: " + std::to_string(std::max(1, it.cost)) + ")";
        it.button.setLabel(lbl);
    }
}

themeStoreState::themeStoreState(StateMachine& sm): stateMachine(sm), 
    backButton(
        17.0f, 17.0f,
        50, 50, "", 0, [this] () {
            stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
        }
    ),
    backIcon()
{}

void themeStoreState::onEnter() {
    pd.load();
    ThemeManager::setSelected(pd.getSelectedTheme());
    _snowInit = false;
    if (ThemeManager::current().effect == ThemeEffect::Snow && !_snowInit) { _snow.init(180); _snowInit = true; }
    points.setText("Money: " + std::to_string(pd.getTotalScore()));
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, 0, 250);

    backIcon.load("src/resources/icons/arrow.backward.png");
    backIcon.setSize(28.0f);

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
                    } else {
                        return; // cannot afford
                    }
                } else {
                    cur.setSelectedTheme(id);
                    ThemeManager::setSelected(id);
                    cur.save();
                }
                pd.load();
                points.setText("Money: " + std::to_string(pd.getTotalScore()));
                refreshItemLabels(items, pd);
                // re-style after purchase/selection
                const Theme& thNow = ThemeManager::current();
                for (auto& it : items) {
                    const bool isActive = (it.id == pd.getSelectedTheme());
                    const bool owned = pd.ownsTheme(it.id);
                    const bool afford = pd.canAfford(it.cost);
                    if (isActive) {
                        it.button.setBackgroundColor(thNow.buttonPressed);
                        it.button.setHoverColor(thNow.buttonPressed);
                        it.button.setPressedColor(thNow.buttonPressed);
                        it.button.setTextColor(thNow.menuButtonText);
                    } else if (!owned && !afford) {
                        applyDisabledButton(it.button);
                    } else {
                        if (thNow.id == "classic") applyClassicMenuButton(it.button);
                        else applyThemeButton(it.button, thNow);
                        it.button.setTextColor(thNow.menuButtonText);
                    }
                }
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
            applyClassicMenuButton(backButton);
            for (auto& it : items) { applyClassicMenuButton(it.button); it.button.setTextColor(WHITE); }
        } else {
            applyThemeButton(backButton, th);
            backButton.setTextColor(th.menuButtonText);
            for (auto& it : items) { applyThemeButton(it.button, th); it.button.setTextColor(th.menuButtonText); }
        }
        _themeIdCache = th.id;
    }

    // first pass: labels + disabled styling based on funds/owned/active
    refreshItemLabels(items, pd);
    {
        const Theme& th = ThemeManager::current();
        for (auto& it : items) {
            const bool isActive = (it.id == pd.getSelectedTheme());
            const bool owned = pd.ownsTheme(it.id);
            const bool afford = pd.canAfford(it.cost);
            if (isActive) {
                it.button.setBackgroundColor(th.buttonPressed);
                it.button.setHoverColor(th.buttonPressed);
                it.button.setPressedColor(th.buttonPressed);
                it.button.setTextColor(th.menuButtonText);
            } else if (!owned && !afford) {
                applyDisabledButton(it.button);
            }
        }
    }
}

void themeStoreState::handleInput() {
    backButton.update();
    const std::string active = ThemeManager::current().id;
    for (auto& it : items) {
        if (it.id == active) continue; // active theme unclickable
        const bool owned = pd.ownsTheme(it.id);
        const bool afford = pd.canAfford(it.cost);
        if (!owned && !afford) continue; // disabled: no hover/click
        it.button.update();
    }
}

void themeStoreState::update(float dt){
    const Theme& th = ThemeManager::current();

    if (ThemeManager::current().effect == ThemeEffect::Snow && _snowInit) { _snow.update(dt); }

    // live theme swap: reskin
    if (th.id != _themeIdCache) {
        title.setColor(th.textPrimary);
        points.setColor(th.textPrimary);
        leftHeader.setColor(th.textPrimary);
        rightHeader.setColor(th.textPrimary);
        if (th.id == "classic") {
            applyClassicMenuButton(backButton);
            backButton.setTextColor(WHITE);
            for (auto& it : items) { applyClassicMenuButton(it.button); it.button.setTextColor(WHITE); }
        } else {
            applyThemeButton(backButton, th);
            backButton.setTextColor(th.menuButtonText);
            for (auto& it : items) { applyThemeButton(it.button, th); it.button.setTextColor(th.menuButtonText); }
        }
        _themeIdCache = th.id;
        refreshItemLabels(items, pd);
    }

    // live funds change: reload and restyle
    PlayerData cur; cur.load();
    if (cur.getTotalScore() != pd.getTotalScore()) {
        pd = cur;
        points.setText("Money: " + std::to_string(pd.getTotalScore()));
        refreshItemLabels(items, pd);
        for (auto& it : items) {
            const bool isActive = (it.id == pd.getSelectedTheme());
            const bool owned = pd.ownsTheme(it.id);
            const bool afford = pd.canAfford(it.cost);
            if (isActive) {
                it.button.setBackgroundColor(th.buttonPressed);
                it.button.setHoverColor(th.buttonPressed);
                it.button.setPressedColor(th.buttonPressed);
                it.button.setTextColor(th.menuButtonText);
            } else if (!owned && !afford) {
                applyDisabledButton(it.button);
            } else {
                if (th.id == "classic") applyClassicMenuButton(it.button);
                else applyThemeButton(it.button, th);
                it.button.setTextColor(th.menuButtonText);
            }
        }
    }
}

void themeStoreState::render() {
    const Theme& th = ThemeManager::current();
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom);

    if (ThemeManager::current().effect == ThemeEffect::Snow && _snowInit) { _snow.draw(); }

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
    backButton.render(titleFont);

    Rectangle btnRect = backButton.getRect();
    float iconX = btnRect.x + btnRect.width / 2.0f;
    float iconY = btnRect.y + btnRect.height / 2.0f + 2.5f;
    backIcon.render(iconX, iconY, WHITE);

    for (auto& it : items) it.button.render(titleFont);
}

void themeStoreState::onExit() {
    UnloadFont(titleFont);
    _snowInit = false;
}
