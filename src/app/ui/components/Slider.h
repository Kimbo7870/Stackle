/*
 * Slider.h
 *
 *  Author: Jan Schweikert
 *
 *      Interactive slider UI component for numeric value selection within a range.
 */

#ifndef SRC_APP_UI_COMPONENTS_SLIDER_H_
#define SRC_APP_UI_COMPONENTS_SLIDER_H_

#include <functional>
#include <string>
#include "Label.h"
#include "raylib.h"

namespace app::ui
{
    class Slider
    {
    public:
        Slider(float x, float y, float width, float height, float minValue, float maxValue, float initialValue,
               std::function<void(float)> onValueChanged = nullptr);

        void update();
        void render() const;

        void setValue(float value);
        void setOnValueChanged(std::function<void(float)> callback);

        float getValue() const { return _value; }
        float getPercentage() const { return (_value - _minValue) / (_maxValue - _minValue); }
        std::string getValueText() const;

    private:
        Rectangle _trackRect;
        float _handleRadius;

        float _minValue;
        float _maxValue;
        float _value;

        std::function<void(float)> _onValueChanged;

        bool _isDragging = false;
        bool _isInitialized = false;

        Color _trackColor = {255, 255, 255, 33};
        Color _fillColor = {255, 255, 255, 150};
        Color _handleColor = {255, 255, 255, 255};
        Color _handleHoverColor = {200, 200, 200, 255};

        void updateHandlePosition(float mouseX);
        Vector2 getHandlePosition() const;
    };
}

#endif
