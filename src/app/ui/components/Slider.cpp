/*
 * Slider.cpp
 *
 *  Author: Jan Schweikert
 *
 *      Implementation of slider UI component.
 */

#include "Slider.h"
#include <sstream>
#include <iomanip>
#include <cmath>

namespace app::ui {

Slider::Slider(float x, float y, float width, float height, 
               float minValue, float maxValue, float initialValue,
               std::function<void(float)> onValueChanged)
    : _trackRect{ x, y + height / 2.0f - 2.0f, width, 4.0f },
      _handleRadius(height / 2.0f),
      _minValue(minValue),
      _maxValue(maxValue),
      _value(initialValue),
      _onValueChanged(onValueChanged)
{
    _value = fmaxf(_minValue, fminf(_maxValue, initialValue));
    _isInitialized = true;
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

void Slider::render() const {
    DrawRectangleRounded(_trackRect, 1.0f, 20, _trackColor);
    
    float fillWidth = _trackRect.width * getPercentage();
    Rectangle fillRect = { _trackRect.x, _trackRect.y, fillWidth, _trackRect.height };
    DrawRectangleRounded(fillRect, 1.0f, 20, _fillColor);

    Vector2 handlePos = getHandlePosition();
    Color handleColor = _isDragging ? _handleHoverColor : _handleColor;
    DrawCircleV(handlePos, _handleRadius, handleColor);
}

void Slider::setValue(float value) {
    _value = fmaxf(_minValue, fminf(_maxValue, value));
    
    if (_isInitialized && _onValueChanged) {
        _onValueChanged(_value);
    }
}

std::string Slider::getValueText() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0) << (_value * 100.0f) << "%";
    return oss.str();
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
