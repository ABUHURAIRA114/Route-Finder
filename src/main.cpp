#include "Intermediate.h"

System sys;

int main()
{
    Color darkGreen = {20, 160, 133, 255};

    int screenWidth = 1600;
    int screenHeight = 900;

    InitWindow(screenWidth, screenHeight, "Wheels On The Bus");
    sys.Start();
    SetTargetFPS(60);

    while (!sys.showUI || !sys.buttons[4].IsClicked())
    { 
        sys.Update(); 

        BeginDrawing();
        ClearBackground(darkGreen);
        sys.Draw();
        DrawText(sys.selected ? sys.selected->name.c_str() : "NA", 10, 10, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}