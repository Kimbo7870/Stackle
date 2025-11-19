/*
 * ThemeStyles.h
 *
 *  Author:
 *
 *      styling utilities for UI components.
 *      provides helper functions to apply theme colors to buttons and other elements.
 */

// NEW CODE //
#ifndef APP_UI_THEMESTYLES_H
#define APP_UI_THEMESTYLES_H

#include "core/theme.h"
#include "app/ui/components/Button.h"

enum class ButtonRole { Menu, Action };

static inline void applyButtonRole(app::ui::Button& b, const Theme& th, ButtonRole role){
    if (role == ButtonRole::Menu){
        b.setBackgroundColor({  70, 140, 220, 220 });
        b.setHoverColor     ({ 100, 170, 240, 255 });
        b.setPressedColor   ({  50, 120, 200, 255 });
    } else { 
        b.setBackgroundColor(th.buttonBg);
        b.setHoverColor     (th.buttonHover);
        b.setPressedColor   (th.buttonPressed);
    }                                          
}     

#endif // APP_UI_THEMESTYLES_H