#pragma once

#include "../Classes/Classes.h"

Button::Button(const std::string& text, float x, float y, float width, float height, Color color)
    : BoxObject(text, x, y, width, height, color), text(text)
{
}

void Button::Draw()
{
    DrawRectangle((int)x, (int)y, (int)width, (int)height, color);

    int fontSize = 16;
    int textWidth = MeasureText(text.c_str(), fontSize);
    int textX = (int)(x + (width - textWidth) / 2.0f);
    int textY = (int)(y + (height - fontSize) / 2.0f);
    DrawText(text.c_str(), textX, textY, fontSize, BLACK);
}
