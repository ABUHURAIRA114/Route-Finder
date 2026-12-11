#pragma once

#include "raylib.h"
#include <string>

struct Button
{
    std::string text;
    float x, y, width, height;
    float paddingX, paddingY;
    Color backgroundColor;
    Color frontColor;

    Button(const std::string& text, float x, float y, float width, float height,
           float paddingX, float paddingY, Color backgroundColor, Color frontColor);

    bool IsHovered() const;
    void Draw() const;
};
