/*
 * theme.h
 *
 *  Author:
 *
 *      Manages theme selection and retrieval for consistent UI styling across the application.
 */

#pragma once
#include "raylib.h"
#include <string>
#include <vector>

enum class ThemeEffect { None, Snow };

struct Theme {
    std::string id;
    std::string displayName;
    int cost;                  // points to buy

    // Core colors (used across states)
    Color bgTop;
    Color bgBottom;
    Color textPrimary;

    // Fine-grained text colors (default to textPrimary)
    Color menuButtonText;
    Color gameText;
    Color uiButtonText; 
    Color levelCompletedText;

    // Buttons background palette
    Color buttonBg;
    Color buttonHover;
    Color buttonPressed;

    std::vector<Color> tilePalette;

    // for file palette
    std::vector<std::string> tileTexturePaths;

    // Assets (fallback to stars)
    std::string primaryIconPath;

    // Optional SFX/Music
    ThemeEffect effect;
};

namespace ThemeRegistry {
    const Theme& get(const std::string& id);
    const Theme& defaultTheme();
    const std::vector<Theme>& all();
}
