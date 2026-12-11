#include "../Classes/Classes.h"

void System::Start()
{
    mapObjects.emplace_back("Object 1", 100, 100, 50, 50, GRAY);
    mapObjects.emplace_back("Object 2", 200, 150, 75, 75, RED);
    mapObjects.emplace_back("Object 3", 300, 200, 100, 100, GRAY);

    const Color darkYellow = {204, 204, 0, 255};
    buttons.emplace_back("Road", 20, 20, 150, 56, 12, 8, GRAY, RAYWHITE);
    buttons.emplace_back("House", 185, 20, 150, 56, 12, 8, ORANGE, RAYWHITE);
    buttons.emplace_back("Bus Stop", 350, 20, 150, 56, 12, 8, darkYellow, RAYWHITE);
}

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

    for (const auto& button : buttons)
    {
        button.Draw();
    }
}