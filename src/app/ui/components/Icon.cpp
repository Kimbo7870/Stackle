/*
 * Icon.cpp
 *
 *  Author: Jan Schweikert
 *
 *      Implementation of icon/image UI component.
 */

#include "Icon.h"
#include <iostream>

namespace app::ui {

Icon::Icon(const std::string& texturePath, float size)
    : _size(size), _path(texturePath) {
    load(texturePath);
}

Icon::Icon() : _size(30.0f) {
    _texture = {0};
}

void Icon::load(const std::string& texturePath) {
    _path = texturePath;
    _texture = LoadTexture(texturePath.c_str());
    
    if (_texture.id == 0) {
        std::cerr << "Failed to load icon: " << texturePath << std::endl;
    }
}

void Icon::render(float x, float y, Color tint) const {
    if (!isLoaded()) {
        return;
    }
    
    float scale = _size / _texture.width;
    
    Vector2 position = {
        x - _size / 2.0f,
        y - _size / 2.0f
    };
    
    DrawTextureEx(_texture, position, 0.0f, scale, tint);
}

void Icon::unload() {
    if (isLoaded()) {
        UnloadTexture(_texture);
        _texture = {0};
    }
}

}