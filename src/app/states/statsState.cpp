/*
 * statsState.cpp
 *
 *  Created on: Oct 21, 2025
 *      Author: jyeun
 *
 *      Implementation of the statistics display state
 */

#include "statsState.h"
#include "mainMenuState.h"
#include <string>
#include <algorithm>

#include "app/ui/components/ThemeManager.h"
#include "app/ui/components/ThemeStyles.h"

using app::ui::Label;
using app::ui::TextAlignment;

statsState::statsState(StateMachine& sm) : stateMachine(sm),
    titleLabel(
        { GetScreenWidth() / 2.0f, 60.0f },
        "STATISTICS",
        80,
        WHITE,
        TextAlignment::CENTER
    ),
    backButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() - 220,
        400, 80, "BACK", 40, [this]() {
            stateMachine.popState();
        }
    ),
        scoreLabel(
        { 95, 45 },
        "0",
        38,
        WHITE,
        TextAlignment::CENTER
    ) {}

void statsState::onEnter()
{
    // Load fonts for rendering
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, nullptr, 250);  
	// theme button colors
    const Theme& th = ThemeManager::current();
    _snowInit = false;
    if (th.effect == ThemeEffect::Snow && !_snowInit) { _snow.init(180); _snowInit = true; }

    backButton.setBackgroundColor(th.buttonBg);
    backButton.setHoverColor(th.buttonHover);
    backButton.setPressedColor(th.buttonPressed);
    backButton.setTextColor(th.menuButtonText);

    star0Icon.load("src/resources/icons/star0.png");
    star1Icon.load("src/resources/icons/star1.png");
    star2Icon.load("src/resources/icons/star2.png");
    star3Icon.load("src/resources/icons/star3.png");
    starLockIcon.load("src/resources/icons/starlock.png");

    star0Icon.setSize(32.0f);
    star1Icon.setSize(32.0f);
    star2Icon.setSize(32.0f);
    star3Icon.setSize(32.0f);
    starLockIcon.setSize(32.0f);

    currencyIcon.load("src/resources/icons/dollarsign.circle.png");
    currencyIcon.setSize(44.0f);

    playerStats.load();
    scoreLabel.setText(std::to_string(playerStats.getTotalScore()));
    std::string s = std::to_string(playerStats.getTotalScore());
    // adjust position based on length
    if (s.length() == 3) scoreLabel.setPosition({110, 45});
    if (s.length() == 4) scoreLabel.setPosition({120, 45});

    if (th.id == "classic") {
        scoreLabel.setColor(WHITE);
    } else {
        Color c = th.textPrimary;
        if (th.id == "christmas") {
            Color yellow = {230, 194, 64, 255};
            c = yellow;
        }

        scoreLabel.setColor(c);
    }
}

void statsState::handleInput()
{
    // Update button input
    backButton.update();
}

void statsState::update(float dt)
{
    if (ThemeManager::current().effect == ThemeEffect::Snow && _snowInit) { _snow.update(dt); }
    (void)dt; // Suppress unused parameter warning
}

void statsState::render()
{
    // use theme gradient + text colors
    const Theme& th = ThemeManager::current();
    Color topBg    = th.bgTop;
    Color bottomBg = th.bgBottom;
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), topBg, bottomBg);

    // snow if snow
    if (ThemeManager::current().effect == ThemeEffect::Snow && _snowInit) { _snow.draw(); }

    scoreLabel.render(titleFont);
    // currencyIcon.render(45.0f, 45.0f, WHITE);
    Color yellow = {230, 194, 64, 255};
    Color moneyCol = (th.id == "christmas") ? yellow : WHITE;
    currencyIcon.render(45.0f, 45.0f, moneyCol);


    // Draw title
    titleLabel.setColor(th.textPrimary);
    titleLabel.render(titleFont);

    // Layout parameters
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());
    float lineHeight = 60.0f;
    float startY = 180.0f;

    // Helper lambda to draw a stat line (centered)
    auto drawStatLine = [&](float y, const std::string& label, const std::string& value) {
        // Label and value combined, centered on screen
        std::string fullText = label + " " + value;
        Vector2 centerPos{ screenW * 0.5f, y };
        Label statWidget(centerPos, fullText, 40, th.textPrimary, TextAlignment::CENTER);
        statWidget.render(titleFont);
    };

    // Draw player statistics
    float currentY = startY;

    // Player name
    drawStatLine(currentY, "Player Name:", playerStats.getUsername());
    currentY += lineHeight;

    // Soft currency
    drawStatLine(currentY, "Total Stars:", std::to_string(playerStats.getTotalStars()));
    currentY += lineHeight;

    // Highest level unlocked
    drawStatLine(currentY, "Highest Level:", std::to_string(playerStats.getHighestLevelUnlocked()));
    currentY += lineHeight + 20.0f; // Extra space before level stars

    // New UI for level stars
    drawLevelStarsGrid(th);

    // Draw back button
    backButton.render(titleFont);

    // DrawText("(Stats are placeholders - connect to save system)",
    //          20, GetScreenHeight() - 25, 16,
    //          Color{ th.textPrimary.r, th.textPrimary.g, th.textPrimary.b, 180 });
}

const app::ui::Icon& statsState::pickStarIconForLevel(int levelNumber) const
{
    // Locked levels show lock icon
    if (levelNumber > playerStats.getHighestLevelUnlocked()) {
        return starLockIcon;
    }

    // Star count >3 (or <0) is invalid → show star0 visually
    int rawStars = playerStats.getStars(levelNumber);
    int earned = (rawStars >= 0 && rawStars <= 3) ? rawStars : 0;

    switch (earned) {
        case 0:  return star0Icon;
        case 1:  return star1Icon;
        case 2:  return star2Icon;
        default: return star3Icon;
    }
}

void statsState::drawLevelStarsGrid(const Theme& th)
{
    const float screenW = (float)GetScreenWidth();
    const float screenH = (float)GetScreenHeight();

    const int totalLevels = 10;
    const int cols = 5;
    const int rows = 2;

    const float panelW = screenW * 0.52f; // CONTROL : width of panel
    const float panelX = (screenW - panelW) * 0.5f;

    const float padX = panelW * 0.045f;
    const float availW = panelW - 2.0f * padX;

    const float colGap = availW * 0.02f;
    const float cellW  = (availW - colGap * (cols - 1)) / cols;

    const float contentScale = 0.90f;  // CONTROL : scale of content inside panel

    const float starIconSize = cellW * 0.62f * contentScale;  // CONTROL : size of each star icon
    const float labelSize    = starIconSize * 0.38f;

    const float starToLabelGap = screenH * 0.01f * contentScale; // gap between star icon and corresponding level text label is 0.01f (1% screen size)

    const float rowGap = starIconSize * 0.45f;

    const float cellH = starIconSize + starToLabelGap + labelSize + starIconSize * 0.05f;

    const float gridW = cols * cellW + (cols - 1) * colGap;
    const float gridH = rows * cellH + (rows - 1) * rowGap;

    const float padY = starIconSize * 0.18f; // CONTROL : vertical padding inside panel

    const float panelH = gridH + 2 * padY;
    const float panelY = screenH * 0.58f - panelH * 0.5f;

    Rectangle panelRect{ panelX, panelY, panelW, panelH };

    Color panelTint = th.textPrimary;
    panelTint.a = 45;
    DrawRectangleRounded(panelRect, 0.10f, 16, panelTint);

    const float startX = panelX + padX;
    const float startY = panelY + padY;

    // Set all icons to computed size
    star0Icon.setSize(starIconSize);
    star1Icon.setSize(starIconSize);
    star2Icon.setSize(starIconSize);
    star3Icon.setSize(starIconSize);
    starLockIcon.setSize(starIconSize);

    for (int i = 0; i < totalLevels; ++i) {
        const int levelNumber = i + 1;
        const int r = i / cols;
        const int c = i % cols;

        const float cellX = startX + c * (cellW + colGap);
        const float cellY = startY + r * (cellH + rowGap);
        const float centerX = cellX + cellW * 0.5f;

        // Star icon on top
        const app::ui::Icon& icon = pickStarIconForLevel(levelNumber);
        const float iconCenterY = cellY + starIconSize * 0.5f;
        icon.render(centerX, iconCenterY, WHITE);

        // Level label under star
        std::string lvlText = "Level " + std::to_string(levelNumber);
        const float labelCenterY =
            iconCenterY + starIconSize * 0.5f + starToLabelGap + labelSize * 0.5f;

        Vector2 labelPos{ centerX, labelCenterY };
        Label lvlLabel(labelPos, lvlText, (int)labelSize, th.textPrimary, TextAlignment::CENTER);
        lvlLabel.render(titleFont);
    }
}



void statsState::onExit()
{
    UnloadFont(titleFont);

    star0Icon.unload();
    star1Icon.unload();
    star2Icon.unload();
    star3Icon.unload();
    starLockIcon.unload();

    _snowInit = false;
}
