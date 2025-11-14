#include "Slider.h"
#include <cmath>
#include <sstream>
#include <iomanip>

namespace app::ui {

Slider::Slider(float x, float y, float width, float height, 
               const std::string& label, float minValue, float maxValue, float initialValue,
               std::function<void(float)> onValueChanged)
    : _trackRect{ x, y + height / 2.0f - 2.0f, width, 4.0f },
      _handleRadius(height / 2.0f),
      _labelText(label),
      _minValue(minValue),
      _maxValue(maxValue),
      _value(initialValue),
      _onValueChanged(onValueChanged),
      _label({ x, y - 30.0f }, label, 20, WHITE, TextAlignment::LEFT),
      _valueLabel({ x + width, y - 30.0f }, "", 20, WHITE, TextAlignment::RIGHT)
{
    setValue(initialValue); // Initialize value label
}

void Slider::update() {
    Vector2 mouse = GetMousePosition();
    Vector2 handlePos = getHandlePosition();
    
    bool isHoveringHandle = CheckCollisionPointCircle(mouse, handlePos, _handleRadius);
    
    if (isHoveringHandle && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        _isDragging = true;
    }
    
    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        _isDragging = false;
    }
    
    if (_isDragging) {
        updateHandlePosition(mouse.x);
    }
}

void Slider::render(const Font& font) const {
    _label.render(font);
    _valueLabel.render(font);
    
    DrawRectangleRounded(_trackRect, 1.0f, 20, _trackColor);
    
    float fillWidth = _trackRect.width * getPercentage();
    Rectangle fillRect = { _trackRect.x, _trackRect.y, fillWidth, _trackRect.height };
    DrawRectangleRounded(fillRect, 1.0f, 20, _fillColor);
    
    // Render handle
    Vector2 handlePos = getHandlePosition();
    Color handleColor = _isDragging ? _handleHoverColor : _handleColor;
    DrawCircleV(handlePos, _handleRadius, handleColor);
}

void Slider::setValue(float value) {
    // Clamp value to range
    _value = fmaxf(_minValue, fminf(_maxValue, value));
    
    // Update value label
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0) << (_value * 100.0f) << "%";
    _valueLabel.setText(oss.str());
    
    // Trigger callback
    if (_onValueChanged) {
        _onValueChanged(_value);
    }
}

void Slider::setOnValueChanged(std::function<void(float)> callback) {
    _onValueChanged = callback;
}

void Slider::updateHandlePosition(float mouseX) {
    float clampedX = fmaxf(_trackRect.x, fminf(_trackRect.x + _trackRect.width, mouseX));
    
    float percentage = (clampedX - _trackRect.x) / _trackRect.width;
    float newValue = _minValue + percentage * (_maxValue - _minValue);
    
    setValue(newValue);
}

Vector2 Slider::getHandlePosition() const {
    float handleX = _trackRect.x + _trackRect.width * getPercentage();
    float handleY = _trackRect.y + _trackRect.height / 2.0f;
    return { handleX, handleY };
}
}