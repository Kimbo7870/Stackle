/*
 * theme.h
 *
 *  Author:
 *
 *      Manages theme selection and retrieval for consistent UI styling across the application.
 */

// Theme definition and registry interfaces
#ifndef SRC_CORE_THEME_H_
#define SRC_CORE_THEME_H_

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

    // Assets (fallback to stars)
    std::string primaryIconPath;
    std::string altIconPath;

    // Optional SFX/Music
    std::string musicPath;
    ThemeEffect effect;
};

namespace ThemeRegistry {
    const Theme& get(const std::string& id);
    const Theme& defaultTheme();
    const std::vector<Theme>& all();
}

#endif