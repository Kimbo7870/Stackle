/*
 * Label.h
 *
 *  Author: Jan Schweikert
 *
 *      text label UI component for rendering strings with customizable font size, color, position, and alignment.
 */

#include "types.h"
#include <string>
#include "raylib.h"

#ifndef SRC_APP_UI_COMPONENTS_LABEL_H_
#define SRC_APP_UI_COMPONENTS_LABEL_H_

namespace app::ui {
    class Label {
    public:
        Label(Vector2 position, const std::string& text, int fontSize, Color color, TextAlignment alignment = TextAlignment::LEFT);

        void render(const Font& font) const;

        void setText(const std::string& text) { _text = text; }
        void setPosition(Vector2 position) { _position = position; }
        void setColor(Color color) { _color = color; }
        void setFontSize(int size) { _fontSize = size; }
        void setTextAlignment(TextAlignment alignment) { _alignment = alignment; }

    private:
        Vector2 _position;
        std::string _text;
        int _fontSize;
        Color _color;
        TextAlignment _alignment;
    };
}
#endif