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
#include <iostream>
#include <string>

using app::ui::Label;
using app::ui::TextAlignment;

statsState::statsState(StateMachine& sm)
    : stateMachine(sm),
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
      )
{
    // Initialize default player stats (would ideally load from disk)
    playerStats.playerName = "Player";
    playerStats.highestLevelUnlocked = 1;
    playerStats.softCurrency = 0;
    playerStats.bestScore = 0;
    playerStats.levelStars = { 0, 0, 0, 0 }; // 4 levels for now
}

void statsState::onEnter()
{
    // Load fonts for rendering
    titleFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 80, nullptr, 250);
    statsFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 40, nullptr, 250);
    
    // TODO: Load actual player stats from save file
    // playerStats = SaveDataManager::load();
}

void statsState::handleInput()
{
    // Update button input
    backButton.update();
}

void statsState::update(float dt)
{
    (void)dt; // Suppress unused parameter warning
}

void statsState::render()
{
    // Background gradient (similar to gameState)
    Color topBg    = { 150, 200, 255, 255 };
    Color bottomBg = {  90, 140, 220, 255 };
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), topBg, bottomBg);

    // Draw title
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
        Label statWidget(centerPos, fullText, 40, WHITE, TextAlignment::CENTER);
        statWidget.render(statsFont);
    };

    // Draw player statistics
    float currentY = startY;

    // Player name
    drawStatLine(currentY, "Player Name:", playerStats.playerName);
    currentY += lineHeight;

    // Best score
    drawStatLine(currentY, "Best Score:", std::to_string(playerStats.bestScore));
    currentY += lineHeight;

    // Soft currency
    drawStatLine(currentY, "Currency:", std::to_string(playerStats.softCurrency));
    currentY += lineHeight;

    // Highest level unlocked
    drawStatLine(currentY, "Highest Level:", std::to_string(playerStats.highestLevelUnlocked));
    currentY += lineHeight + 20.0f; // Extra space before level stars

    // Draw level stars section header
    Vector2 starsHeaderPos{ screenW * 0.5f, currentY };
    Label starsHeaderLabel(starsHeaderPos, "Level Stars:", 40, WHITE, TextAlignment::CENTER);
    starsHeaderLabel.render(statsFont);
    currentY += lineHeight;

    // Draw stars for each level
    for (size_t i = 0; i < playerStats.levelStars.size(); ++i) {
        int stars = playerStats.levelStars[i];
        std::string levelText = "Level " + std::to_string(i + 1) + ": " + std::to_string(stars) + "/3 ⭐";
        
        // Draw level number and stars (centered)
        Vector2 levelPos{ screenW * 0.5f, currentY };
        Label levelLabel(levelPos, levelText, 35, WHITE, TextAlignment::CENTER);
        levelLabel.render(statsFont);
        
        currentY += lineHeight;
    }

    // Draw back button
    backButton.render(statsFont);

    // Draw footer info
    DrawText("(Stats are placeholders - connect to save system)", 20, GetScreenHeight() - 25, 16, { 200, 200, 200, 255 });
}

void statsState::onExit()
{
    // Unload fonts
    UnloadFont(titleFont);
    UnloadFont(statsFont);
    
    // TODO: Save player stats if modified
    // SaveDataManager::save(playerStats);
}
