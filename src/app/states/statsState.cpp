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

#include "app/ui/components/ThemeManager.h"
#include "app/ui/components/ThemeStyles.h"

using app::ui::Label;
using app::ui::TextAlignment;

statsState::statsState(StateMachine& sm) :
	stateMachine(sm),
    titleLabel(
        { GetScreenWidth() / 2.0f, 60.0f },
        "STATISTICS",
        80,
        WHITE,
        TextAlignment::CENTER
    ),
    backButton(
        (GetScreenWidth() - 400) / 2.0f,
        GetScreenHeight() - 120,
        400, 80, "BACK", 40, [this]() {
            stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
        }
    ) {}

void statsState::onEnter()
{
    // Load fonts for rendering
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, nullptr, 250);
    
	// theme button colors
    const Theme& th = ThemeManager::current();
    _snowInit = false;
    if (ThemeManager::current().effect == ThemeEffect::Snow && !_snowInit) { _snow.init(180); _snowInit = true; }

    backButton.setBackgroundColor(th.buttonBg);
    backButton.setHoverColor(th.buttonHover);
    backButton.setPressedColor(th.buttonPressed);
    backButton.setTextColor(th.menuButtonText);

	playerStats.load();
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

    // Draw level stars section header
    Vector2 starsHeaderPos{ screenW * 0.5f, currentY };
    Label starsHeaderLabel(starsHeaderPos, "Level Stars:", 40, th.textPrimary, TextAlignment::CENTER);
    starsHeaderLabel.render(titleFont);
    currentY += lineHeight;

    // Draw stars for each level
    for (size_t i = 0; i < 10; ++i) {
        int stars = playerStats.getStars(i + 1);
        std::string levelText = "Level " + std::to_string(i + 1) + ": " + std::to_string(stars) + "/3";
        
        // Draw level number and stars (centered)
        Vector2 levelPos{ screenW * 0.5f, currentY };
        Label levelLabel(levelPos, levelText, 35, th.textPrimary, TextAlignment::CENTER);
        levelLabel.render(titleFont);
        
        currentY += lineHeight;
    }

    // Draw back button
    backButton.render(titleFont);

    // Draw footer info
    DrawText("(Stats are placeholders - connect to save system)",
             20, GetScreenHeight() - 25, 16,
             Color{ th.textPrimary.r, th.textPrimary.g, th.textPrimary.b, 180 });
}

void statsState::onExit()
{
    // Unload fonts
    UnloadFont(titleFont);
    
    // TODO: Save player stats if modified
    // SaveDataManager::save(playerStats);
    _snowInit = false;
}
