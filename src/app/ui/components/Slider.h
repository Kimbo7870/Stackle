#include <string>
#include <functional>
#include "types.h"
#include "Label.h"
#include "raylib.h"


#ifndef SRC_APP_UI_COMPONENTS_SLIDER_H_
#define SRC_APP_UI_COMPONENTS_SLIDER_H_

namespace app::ui {
class Slider {
public:
    Slider(float x, float y, float width, float height, 
    const std::string& label, float minValue, float maxValue, float initialValue,
    std::function<void(float)> onValueChanged = nullptr);
    
    void update();
    void render(const Font& font) const;

    // Setters
    void setValue(float value);
    void setOnValueChanged(std::function<void(float)> callback);

    float getValue() const { return _value; }
    float getPercentage() const { return (_value - _minValue) / (_maxValue - _minValue); }

private:
    Rectangle _trackRect;
    float _handleRadius;

    std::string _labelText;
    float _minValue;
    float _maxValue;
    float _value;

    std::function<void(float)> _onValueChanged;

    bool _isDragging = false;

    Color _trackColor = {255, 255, 255, 33};
    Color _fillColor = {255, 255, 255, 150};
    Color _handleColor = {255, 255, 255, 255};
    Color _handleHoverColor = {200, 200, 200, 255};
    
    Label _label;
    Label _valueLabel;
    
    void updateHandlePosition(float mouseX);
    Vector2 getHandlePosition() const;
};
}

#endif