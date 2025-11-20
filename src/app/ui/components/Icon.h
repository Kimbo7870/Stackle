/*
 * Icon.h
 *
 *  Author: Jan Schweikert
 *
 *      Image/icon UI component for rendering specified positions and sizes.
 */

#ifndef APP_UI_COMPONENTS_ICON_H_
#define APP_UI_COMPONENTS_ICON_H_

#include "raylib.h"
#include <string>

namespace app::ui {

class Icon {
public:
    Icon(const std::string& texturePath, float size = 30.0f);
    Icon();
    
    void load(const std::string& texturePath);
    void render(float x, float y, Color tint = WHITE) const;
    void unload();
    
    void setSize(float size) { _size = size; }
    float getSize() const { return _size; }
    bool isLoaded() const { return _texture.id != 0; }

private:
    Texture2D _texture;
    float _size;
    std::string _path;
};

}
#endif