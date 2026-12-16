#pragma once

#include "../Classes/Classes.h"

Button::Button(const std::string& text, float x, float y, float width, float height, Color color)
    : BoxObject(text, x, y, width, height, color), text(text)
{
}

bool Button::IsClicked() const
{
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && IsHovered();
}

bool Button::IsHovered() const
{
    Vector2 mouse = GetMousePosition();
    return mouse.x >= x && mouse.x <= x + width &&
           mouse.y >= y && mouse.y <= y + height;
}

void Button::Draw() const
{
    DrawRectangle((int)x, (int)y, (int)width, (int)height, color);

    int fontSize = 16;
    int textWidth = MeasureText(text.c_str(), fontSize);
    int textX = (int)(x + (width - textWidth) / 2.0f);
    int textY = (int)(y + (height - fontSize) / 2.0f);
    DrawText(text.c_str(), textX, textY, fontSize, BLACK);
}
