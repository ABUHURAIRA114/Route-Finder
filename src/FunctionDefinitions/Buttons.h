#pragma once

#include "../Classes/Classes.h"

Button::Button(const std::string& text, float x, float y, float width, float height,
               float paddingX, float paddingY, Color backgroundColor, Color frontColor)
    : text(text),
      x(x),
      y(y),
      width(width),
      height(height),
      paddingX(paddingX),
      paddingY(paddingY),
      backgroundColor(backgroundColor),
      frontColor(frontColor)
{
}

bool Button::IsClicked() const
{
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsHovered();
}

bool Button::IsHovered() const
{
    const Vector2 mouse = GetMousePosition();
    return mouse.x >= x && mouse.x <= x + width &&
           mouse.y >= y && mouse.y <= y + height;
}

void Button::Draw() const
{
    Color fillColor = backgroundColor;
    if (IsHovered())
    {
        fillColor.r = static_cast<unsigned char>(fillColor.r * 0.75f);
        fillColor.g = static_cast<unsigned char>(fillColor.g * 0.75f);
        fillColor.b = static_cast<unsigned char>(fillColor.b * 0.75f);
    }

    DrawRectangle(static_cast<int>(x), static_cast<int>(y),
                  static_cast<int>(width), static_cast<int>(height), fillColor);

    const int fontSize = 20;
    const int textWidth = MeasureText(text.c_str(), fontSize);
    const float contentWidth = width - paddingX * 2.0f;
    const float contentHeight = height - paddingY * 2.0f;
    const int textX = static_cast<int>(x + paddingX + (contentWidth - textWidth) / 2.0f);
    const int textY = static_cast<int>(y + paddingY + (contentHeight - fontSize) / 2.0f);
    DrawText(text.c_str(), textX, textY, fontSize, frontColor);
}
