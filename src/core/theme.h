// NEW CODE //
#ifndef SRC_CORE_THEME_H_
#define SRC_CORE_THEME_H_

#include "raylib.h"
#include <string>
#include <vector>

enum class ThemeEffect { None, Snow }; ///

struct Theme { ///
    std::string id;            ///
    std::string displayName;   ///
    int cost;                  /// // points to buy

    // Core colors (used across states)
    Color bgTop;               ///
    Color bgBottom;            ///
    Color textPrimary;         ///
    Color buttonBg;            ///
    Color buttonHover;         ///
    Color buttonPressed;       ///
    std::vector<Color> tilePalette; /// // used for GameState block colors

    // Assets (fallback to stars)
    std::string primaryIconPath;   /// // e.g. star.fill.png
    std::string altIconPath;       /// // e.g. christmas.tree.png

    // Optional SFX/Music
    std::string musicPath;     ///
    ThemeEffect effect;        ///
};

namespace ThemeRegistry { ///
    const Theme& get(const std::string& id);      ///
    const Theme& defaultTheme();                  ///
    const std::vector<Theme>& all();              ///
}

#endif
