/*
 * Label.cpp
 *
 *  Author: Jan Schweikert
 *
 *      Implementation of text label UI component.
 */

#include "Label.h"

namespace app::ui {

    Label::Label(Vector2 position, const std::string& text, int fontSize, Color color, TextAlignment alignment)
        : _position(position), _text(text), _fontSize(fontSize), _color(color), _alignment(alignment) {}

    void Label::render(const Font& font) const {
        if (_text.empty()) {
            return;
        }

        Vector2 textSize = MeasureTextEx(font, _text.c_str(), static_cast<float>(_fontSize), 1.0f);
        Vector2 drawPos = _position;

        drawPos.y -= textSize.y / 2.0f;

        switch (_alignment) {
            case TextAlignment::LEFT:
                drawPos.x -= textSize.x;
                break;
            case TextAlignment::CENTER:
                drawPos.x -= textSize.x / 2.0f;
                break;
            case TextAlignment::RIGHT:
                drawPos.x += 0;
                break;
        }

        DrawTextEx(font, _text.c_str(), drawPos, static_cast<float>(_fontSize), 1.0f, _color);
    }
}