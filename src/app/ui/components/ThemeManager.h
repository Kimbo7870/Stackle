/*
 * ThemeManager.h
 *
 *  Author:
 *
 *      Global theme manager for selecting and retrieving the current theme.
 *      Provides static methods to switch themes and access current theme data.
 */

#ifndef SRC_APP_UI_THEMEMANAGER_H_
#define SRC_APP_UI_THEMEMANAGER_H_

#include "core/theme.h"
#include <string>

class ThemeManager {
public:
    static void setSelected(const std::string& id);
    static const Theme& current();
    static const std::string& currentId();
private:
    static std::string s_id;
};

#endif
