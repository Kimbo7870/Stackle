#include "levelSelectorState.h"
#include "raylib.h"

#include <fstream>
#include <stdexcept>

#include "third_party/nlohmann/json.hpp"
#include "core/progressManager.h"
#include "core/level.h"
#include "app/states/gameState.h"
#include "app/states/mainMenuState.h"

using nlohmann::json;

levelSelectorState::levelSelectorState(StateMachine& sm)
    : stateMachine(sm) {}

// Called when Level Selector becomes the active state
void levelSelectorState::onEnter() {
    // P1: Load in level list from JSON
    loadLevelsFromList();

    // P2: Layout rectangles for level buttons and back button
    layoutLevelRects();

    // P3: Load title font (same Montserrat as main menu)
    titleFont = LoadFontEx("src/resources/fonts/MontserratStackleTitle.ttf", 72, nullptr, 0);
    if (titleFont.texture.id != 0) {
        hasCustomFont = true;
    } else {
        hasCustomFont = false;
        TraceLog(LOG_WARNING, "LevelSelectorState: Failed to load custom font, using default");
    }
}

// Reads src/levels/levelsList.json and fills the `levels` vector.
void levelSelectorState::loadLevelsFromList() {
    std::ifstream f("src/levels/levelsList.json");
    if (!f) {
        throw std::runtime_error("LevelSelectorState: Cannot open src/levels/levelsList.json");
    }

    json j;
    f >> j;

    if (!j.contains("levels") || !j["levels"].is_array()) {
        throw std::runtime_error("LevelSelectorState: 'levels' not found or not array");
    }

    auto& progress = ProgressManager::getInstance();

    levels.clear();
    for (const auto& entry : j["levels"]) {
        LevelSelectorItem item;

        item.id   = entry.value("id", 0);
        item.name = entry.value("name", std::string("Level"));
        item.filePath = entry.value("file", std::string{});

        // unlocked / completed state is computed here based on ProgressManager
        item.unlocked  = progress.isLevelUnlocked(item.id);
        item.completed = progress.isLevelCompleted(item.id);

        levels.push_back(item);
    }
}

// Compute screen rectangles for each level row + back button
void levelSelectorState::layoutLevelRects() {
    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());

    // Back arrow button (top-left)
    backRect = Rectangle{ 40.0f, 40.0f, 80.0f, 40.0f }; // small clickable area

    // Vertical list for the levels
    const float rowWidth   = 600.0f;
    const float rowHeight  = 80.0f;
    const float rowSpacing = 20.0f;

    const int count = static_cast<int>(levels.size());
    if (count <= 0) {return;}

    const float totalHeight = count * rowHeight + (count - 1) * rowSpacing;

    // Start a bit below the title
    float startY = (screenH - totalHeight) * 0.5f + 80.0f;
    if (startY < 200.0f) {
        startY = 200.0f; // keep it under title region
    }

    const float startX = (screenW - rowWidth) * 0.5f;

    float y = startY;
    for (auto& item : levels) {
        item.rect = Rectangle{ startX, y, rowWidth, rowHeight };
        y += rowHeight + rowSpacing;
    }
}

void levelSelectorState::handleInput() {
    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());
    (void)screenW;
    (void)screenH;

    Vector2 mouse = GetMousePosition();

    // Back button hover logic
    backHovered = CheckCollisionPointRec(mouse, backRect);

    // Level hover logic: only show hover for unlocked levels
    hoveredIndex = -1;
    for (int i = 0; i < static_cast<int>(levels.size()); ++i) {
        if (!levels[i].unlocked) continue;

        if (CheckCollisionPointRec(mouse, levels[i].rect)) {
            hoveredIndex = i;
            break;
        }
    }

    // Click handling
    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        // Back button click -> return to main menu
        if (backHovered) {
            stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            return;
        }

        // Clicking an unlocked level row => start that level
        if (hoveredIndex >= 0 && hoveredIndex < static_cast<int>(levels.size())) {
            const LevelSelectorItem& item = levels[hoveredIndex];
            if (item.unlocked && !item.filePath.empty()) {
                try {
                    LevelData levelData = LevelLoader::fromFile(item.filePath);
                    stateMachine.changeState(std::make_unique<GameState>(levelData, stateMachine, item.id));
                } catch (const std::exception&) {
                    // If level load fails, quietly stay on selector for now (could show a debug message)
                }
            }
        }
    }
}

void levelSelectorState::update(float dt) {
    (void)dt; // currently unused
}

void levelSelectorState::render() {
    // P1: Background gradient (similar to main menu vibe)
    Color topColor    = { 190, 225, 255, 255 };
    Color bottomColor = { 130, 175, 255, 255 };
    DrawRectangleGradientV(
        0, 0,
        GetScreenWidth(),
        GetScreenHeight(),
        topColor,
        bottomColor
    );

    // P2: Title "Select Level"
    const char* titleText = "SELECT LEVEL";
    int titleFontSize = 72;
    float spacing = 0.0f;

    Font fontToUse = hasCustomFont ? titleFont : GetFontDefault();

    Vector2 titleSize = MeasureTextEx(fontToUse, titleText, static_cast<float>(titleFontSize), spacing);
    int titleX = (GetScreenWidth() - static_cast<int>(titleSize.x)) / 2;
    int titleY = 120;

    // shadow for title
    Color shadowColor = { 0, 0, 0, 60 };
    Vector2 shadowPos{
        static_cast<float>(titleX) + 3.0f,
        static_cast<float>(titleY) + 3.0f
    };

    DrawTextEx(fontToUse, titleText, shadowPos, static_cast<float>(titleFontSize), spacing, shadowColor);
    DrawTextEx(fontToUse, titleText, { static_cast<float>(titleX), static_cast<float>(titleY) },
               static_cast<float>(titleFontSize), spacing, WHITE);

    // P3: Back button (top-left)
    Color backBg = backHovered ? Color{ 255, 255, 255, 120 } : Color{ 255, 255, 255, 70 };
    DrawRectangleRounded(backRect, 0.4f, 8, backBg);

    const char* backText = "<";
    int backFontSize = 26;
    int backTextWidth = MeasureText(backText, backFontSize);
    int backTextX = static_cast<int>(backRect.x + (backRect.width - backTextWidth) * 0.5f);
    int backTextY = static_cast<int>(backRect.y + (backRect.height - backFontSize) * 0.5f);
    DrawText(backText, backTextX, backTextY, backFontSize, WHITE);

    // P4: Draw each level row
    for (int i = 0; i < static_cast<int>(levels.size()); ++i) {
        const auto& item = levels[i];
        const Rectangle& rect = item.rect;

        bool isHovered = (i == hoveredIndex);

        // Base colors for normal/unlocked/locked
        Color rowBgUnlocked       = { 255, 255, 255, 60 };
        Color rowBgUnlockedHover  = { 255, 255, 255, 110 };
        Color rowBgLocked         = {  80,  80,  80, 120 }; // more gray and opaque
        
        Color outlineColorUnlocked = { 255, 255, 255, 200 };
        Color outlineColorLocked   = { 150, 150, 150, 200 };

        Color bg;
        Color outline;

        if (item.unlocked) {
            bg = isHovered ? rowBgUnlockedHover : rowBgUnlocked;
            outline = outlineColorUnlocked;
        } else {
            bg = rowBgLocked;
            outline = outlineColorLocked;
        }

        DrawRectangleRounded(rect, 0.25f, 10, bg);
        DrawRectangleRoundedLines(rect, 0.25f, 10, 2.0f, outline);

        // Level name text
        std::string label = item.name; // e.g., "Level 1"
        if (item.completed) {
            // small suffix to show completion
            label += " (completed)";
        }

        int labelFontSize = 32;
        int labelWidth = MeasureText(label.c_str(), labelFontSize);
        int labelX = static_cast<int>(rect.x + 30.0f);
        int labelY = static_cast<int>(rect.y + (rect.height - labelFontSize) * 0.5f);

        Color labelColor = item.unlocked ? WHITE : Color{ 200, 200, 200, 255 };
        DrawText(label.c_str(), labelX, labelY, labelFontSize, labelColor);
    }
}

void levelSelectorState::onExit() {
    if (hasCustomFont) {
        UnloadFont(titleFont);
        hasCustomFont = false;
    }
}
