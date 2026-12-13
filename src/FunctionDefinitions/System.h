#include "../Classes/Classes.h"

void System::Start()
{
    saveSystem.LoadScene(*this);

    const Color darkYellow = {204, 204, 0, 255};
    buttons.emplace_back("Road", 20, 20, 150, 56, 12, 8, GRAY, RAYWHITE);
    buttons.emplace_back("House", 185, 20, 150, 56, 12, 8, ORANGE, RAYWHITE);
    buttons.emplace_back("Bus Stop", 350, 20, 150, 56, 12, 8, darkYellow, RAYWHITE);
    buttons.emplace_back("Quit", GetScreenWidth()-200, 20, 150, 56, 12, 8, RED, RAYWHITE);

    grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
    routesDirty = true;
}

System::~System()
{
    delete grid;
}

void System::AddRoad()
{
    int count = roads.size();
    roads.emplace_back("Road " + to_string(count + 1),
                       550.0f + (count % 4) * 240.0f,
                       120.0f + (count / 4) * 100.0f,
                       200.0f, 50.0f, GRAY);
    selected = &roads.back();
    routesDirty = true;
}

void System::AddHouse()
{
    int count = houses.size();
    houses.emplace_back("House " + to_string(count + 1),
                        550.0f + (count % 6) * 150.0f,
                        200.0f + (count / 6) * 120.0f,
                        90.0f, 90.0f, ORANGE);
    selected = &houses.back();
}

void System::AddStop()
{
    int count = busStops.size();
    const Color darkYellow = {204, 204, 0, 255};
    busStops.emplace_back("Bus Stop " + to_string(count + 1),
                          550.0f + (count % 6) * 150.0f,
                          200.0f + (count / 6) * 150.0f,
                          70.0f, 120.0f, darkYellow);
    selected = &busStops.back();
    routesDirty = true;
}

void System::DeleteSelected()
{
    if (!selected) return;

    string selectedName = selected->name;
    vector<MapObject>* objects = nullptr;

    if (selectedName.rfind("Road ", 0) == 0) objects = &roads;
    else if (selectedName.rfind("House ", 0) == 0) objects = &houses;
    else if (selectedName.rfind("Bus Stop ", 0) == 0) objects = &busStops;

    if (!objects) return;
    if (objects == &roads || objects == &busStops) routesDirty = true;

    for (auto object = objects->begin(); object != objects->end(); ++object)
    {
        if (&*object == selected)
        {
            selected = nullptr;
            objects->erase(object);
            return;
        }
    }

    selected = nullptr;
}

void System::Update()
{
    const bool controlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    if (controlDown && IsKeyPressed(KEY_X))
        saveSystem.SaveScene(*this);

    ButtonHandle();
    SelectionHandle();

    if (IsKeyPressed(KEY_DELETE)) DeleteSelected();

    MoveObject();
    FindRoutes();
}

void System::MoveObject()
{
    if (!selected) return; 
    const float oldX = selected->x;
    const float oldY = selected->y;
    const float oldWidth = selected->width;
    const float oldHeight = selected->height;

    const float movement = 200.0f * GetFrameTime();
    const float scaling = 100.0f * GetFrameTime();
    if (IsKeyDown(MOVE_UP_KEY)) selected->y -= movement;
    if (IsKeyDown(MOVE_LEFT_KEY)) selected->x -= movement;
    if (IsKeyDown(MOVE_DOWN_KEY)) selected->y += movement;
    if (IsKeyDown(MOVE_RIGHT_KEY)) selected->x += movement;

    if (IsKeyDown(SCALE_HEIGHT_UP_KEY)) selected->height += scaling; 
    if (IsKeyDown(SCALE_HEIGHT_DOWN_KEY))
    {
        selected->height -= scaling;
        if (selected->height < 5.0f) selected->height = 5.0f;
    }
    if (IsKeyDown(SCALE_WIDTH_UP_KEY)) selected->width += scaling;
    if (IsKeyDown(SCALE_WIDTH_DOWN_KEY))
    {
        selected->width -= scaling;
        if (selected->width < 5.0f) selected->width = 5.0f;
    }

    const bool affectsRoutes = selected == &school ||
        selected->name.rfind("Road ", 0) == 0 ||
        selected->name.rfind("Bus Stop ", 0) == 0;
    if (affectsRoutes &&
        (selected->x != oldX || selected->y != oldY ||
         selected->width != oldWidth || selected->height != oldHeight))
        routesDirty = true;
}

void System::Draw()    //void DrawRectangle(int posX, int posY, int width, int height, Color color);  
{
    for (const auto& road : roads)
        DrawRectangle(road.x, road.y, road.width, road.height, road.color);

    for (const auto& house : houses)
        DrawRectangle(house.x, house.y, house.width, house.height, house.color);

    for (const auto& stop : busStops)
        DrawRectangle(stop.x, stop.y, stop.width, stop.height, stop.color);

    DrawRectangle(school.x, school.y, school.width, school.height, school.color);

    for (const PathStack& route : routes)
    {
        for (PathNode* pathNode = route.head; pathNode != nullptr; pathNode = pathNode->next)
            DrawCircleV(pathNode->node->worldPosition, 4.0f, RED);
    }

    for (auto& button : buttons) button.Draw();
}

void System::FindRoutes()
{
    if (!routesDirty) return;

    routes.clear();
    if (grid == nullptr)
        grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
    else
        grid->CreateGrid(*this);

    const Vector2 schoolPosition = {
        school.x + school.width / 2.0f,
        school.y + school.height / 2.0f
    };

    for (const MapObject& stop : busStops)
    {
        const Vector2 stopPosition = {
            stop.x + stop.width / 2.0f,
            stop.y + stop.height / 2.0f
        };
        PathFinding pathFinding(grid);
        pathFinding.FindPath(schoolPosition, stopPosition);
        routes.push_back(std::move(pathFinding.path));
    }

    SortRoutes();
    routesDirty = false;
}

void System::SortRoutes()
{
    if (routes.size() > 1)
        QuickSortRoutes(0, static_cast<int>(routes.size()) - 1);
}

void System::QuickSortRoutes(int low, int high)
{
    int left = low;
    int right = high;
    const int pivot = routes[low + (high - low) / 2].count;

    while (left <= right)
    {
        while (routes[left].count < pivot) left++;
        while (routes[right].count > pivot) right--;
        if (left <= right)
        {
            std::swap(routes[left], routes[right]);
            left++;
            right--;
        }
    }

    if (low < right) QuickSortRoutes(low, right);
    if (left < high) QuickSortRoutes(left, high);
}

void System::SelectionHandle()
{
    if (IsKeyPressed(DESELECT_OBJECT_KEY)) 
    {
        selected = NULL;
        return;
    }
    
    if(!IsMouseButtonPressed(MOUSE_SELECTION)) return;
    
    for (auto& road : roads)
    {
        if (road.IsHovered())
        {
            selected = &road;
            break;
        }
    }

    for (auto& house : houses)
    {
        if (house.IsHovered())
        {
            selected = &house;
            break;
        }
    }
    
    for (auto& stop : busStops)
    {
        if (stop.IsHovered())
        {
            selected = &stop;
            break;
        }
    }

    if (school.IsHovered()) selected = &school;
}

void System::ButtonHandle()
{
    if(!IsMouseButtonPressed(MOUSE_SELECTION)) return;
    
    if (!buttons.empty() && buttons[0].IsHovered()) AddRoad(); 
    else if (buttons.size() > 1 && buttons[1].IsHovered()) AddHouse(); 
    else if (buttons.size() > 2 && buttons[2].IsHovered()) AddStop(); 
}