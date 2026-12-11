#include "../Classes/Classes.h"

void System::Update()
{
    for (auto& mapObject : mapObjects)
    {
        if (mapObject.IsClicked())
        {
            selected = &mapObject;
            break;
        }
    }

    MoveObject();
}

void System::MoveObject()
{
    if (!selected) return; 

    const float movement = 200.0f * GetFrameTime();
    const float scaling = 100.0f * GetFrameTime();
    if (IsKeyDown(MOVE_UP_KEY)) selected->y -= movement;
    if (IsKeyDown(MOVE_LEFT_KEY)) selected->x -= movement;
    if (IsKeyDown(MOVE_DOWN_KEY)) selected->y += movement;
    if (IsKeyDown(MOVE_RIGHT_KEY)) selected->x += movement;

    if (IsKeyDown(SCALE_HEIGHT_UP_KEY))
    {
        selected->height += scaling;
    }
    if (IsKeyDown(SCALE_HEIGHT_DOWN_KEY))
    {
        selected->height -= scaling;
        if (selected->height < 5.0f) selected->height = 5.0f;
    }
    if (IsKeyDown(SCALE_WIDTH_UP_KEY))
    {
        selected->width += scaling;
    }
    if (IsKeyDown(SCALE_WIDTH_DOWN_KEY))
    {
        selected->width -= scaling;
        if (selected->width < 5.0f) selected->width = 5.0f;
    }
}

void System::Draw()    //void DrawRectangle(int posX, int posY, int width, int height, Color color);  
{
    for (auto& mapObject : mapObjects)
    {
        DrawRectangle(mapObject.x, mapObject.y, mapObject.width, mapObject.height, mapObject.color);
    }
}