#include "Intermediate.h"

System sys;

int main()
{ 
    MapObject obj1("Object 1", 100, 100, 50, 50, GRAY);
    sys.mapObjects.push_back(MapObject("Object 2", 200, 150, 75, 75, RED));
    sys.mapObjects.push_back(MapObject("Object 3", 300, 200, 100, 100, GRAY));
    const Color darkGreen = {20, 160, 133, 255};

    int screenWidth = 800;
    int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "My first RAYLIB program!");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    { 
        sys.Update(); 

        BeginDrawing();
        ClearBackground(darkGreen);
        sys.Draw();
        const char* selectedName = sys.selected ? sys.selected->name.c_str() : "black";
        DrawText(selectedName, 10, 10, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}