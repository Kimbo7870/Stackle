// NEW CODE //
#ifndef APP_UI_THEMESTYLES_H
#define APP_UI_THEMESTYLES_H

#include "core/theme.h"                    /// 
#include "app/ui/components/Button.h"      /// 

enum class ButtonRole { Menu, Action };    ///  // matches original two looks

static inline void applyButtonRole(app::ui::Button& b, const Theme& th, ButtonRole role){ ///
    if (role == ButtonRole::Menu){                   ///  // original light-blue menu buttons
        b.setBackgroundColor({  70, 140, 220, 220 });///
        b.setHoverColor     ({ 100, 170, 240, 255 });///
        b.setPressedColor   ({  50, 120, 200, 255 });///
    } else {                                         ///  // “action” buttons come from theme
        b.setBackgroundColor(th.buttonBg);           ///
        b.setHoverColor     (th.buttonHover);        ///
        b.setPressedColor   (th.buttonPressed);      ///
    }                                                ///
}                                                    ///

#endif // APP_UI_THEMESTYLES_H