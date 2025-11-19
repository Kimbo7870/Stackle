#ifndef SRC_APP_UI_THEMEMANAGER_H_
#define SRC_APP_UI_THEMEMANAGER_H_

#include "core/theme.h"
#include <string>

class ThemeManager { ///
public:
    static void setSelected(const std::string& id); ///
    static const Theme& current();                  ///
    static const std::string& currentId();         ///  // added for live-refresh
private:
    static std::string s_id;                        ///
};

#endif
