#include "../Classes/Classes.h"

void System::Start()
{
    saveSystem.LoadScene(*this);

    const Color darkYellow = {204, 204, 0, 255};
    buttons.emplace_back("Road", 20, 16, 100, 36, 5, 4, GRAY, RAYWHITE);
    buttons.emplace_back("House", 130, 16, 100, 36, 5, 4, ORANGE, RAYWHITE);
    buttons.emplace_back("Bus Stop", 240, 16, 110, 36, 5, 4, darkYellow, RAYWHITE);
    buttons.emplace_back("Find Routes", 360, 16, 125, 36, 5, 4, GREEN, RAYWHITE);
    buttons.emplace_back("Quit", GetScreenWidth() - 120, 16, 100, 36, 5, 4, RED, RAYWHITE);

    grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
}

System::~System()
{
    ClearDistanceMatrix();
    delete grid;
}

void System::ClearDistanceMatrix()
{
    if (distanceMatrix != nullptr)
    {
        for (int i = 0; i < distanceMatrixSize; i++)
            delete[] distanceMatrix[i];

        delete[] distanceMatrix;
        distanceMatrix = nullptr;
        distanceMatrixSize = 0;
    }

    ClearRouteStack();
    routeCostMatrix.clear();
    bestRoute = RouteResult();
    routeError.clear();
}

void System::SetRouteCostFunction(const RouteCostFunction& costFunction)
{
    routeCostFunction = costFunction;
    routeCostMatrix.clear();
    ClearRouteStack();
    bestRoute = RouteResult();
    routeError.clear();
}

void System::SetStopCoordinates(MapObject& stop,
                                const RouteCoordinate& coordinates)
{
    bool isRouteStop = &stop == &school;
    for (size_t i = 0; i < busStops.size(); ++i)
        if (&stop == &busStops[i]) isRouteStop = true;
    if (!isRouteStop)
        throw invalid_argument("Coordinates can only be set on the depot or a bus stop.");

    stop.SetGeoCoordinates(coordinates.latitude, coordinates.longitude);
    ClearDistanceMatrix();
}

void System::ClearRouteStack()
{
    while (!routeStack.empty()) routeStack.pop();
}

void System::RebuildRouteStack(const vector<MapObject>& stops,
                               const RouteResult& result)
{
    ClearRouteStack();
    for (size_t i = 0; i < result.stopOrder.size(); ++i)
        if (result.stopOrder[i] >= stops.size())
            throw invalid_argument("Route contains a stop index out of range.");

    for (size_t reverse = result.stopOrder.size(); reverse > 0; --reverse)
    {
        const size_t sequence = reverse - 1;
        MapObject stop = stops[result.stopOrder[sequence]];
        stop.routeTotalCost = result.totalCost;
        stop.routeLegCost = sequence < result.legCosts.size()
            ? result.legCosts[sequence] : 0.0;
        stop.routeSequence = sequence;
        // Stack is LIFO: reverse pushes make the first travel stop pop first.
        routeStack.push(stop);
    }
}

void System::AddRoad()
{
    int count = roads.size();
    roads.emplace_back("Road " + to_string(count + 1),
                       550.0f + (count % 4) * 240.0f,
                       120.0f + (count / 4) * 100.0f,
                       200.0f, 50.0f, GRAY);
    selected = &roads.back();
    ClearDistanceMatrix();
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
    ClearDistanceMatrix();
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
    if (objects == &roads || objects == &busStops)
        ClearDistanceMatrix();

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
    if (controlDown && IsKeyPressed(KEY_H))
        showUI = !showUI;

    if (controlDown && IsKeyPressed(KEY_X))
        saveSystem.SaveScene(*this);

    ButtonHandle();
    SelectionHandle();

    if (IsKeyPressed(KEY_DELETE)) DeleteSelected();

    MoveObject();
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
        ClearDistanceMatrix();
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

    if (!showUI) return;

    const Color uiBackground = {80, 80, 80, 255};
    DrawRectangle(0, 0, GetScreenWidth(), 60, uiBackground);
    for (auto& button : buttons) button.Draw();

    const int panelX = 12;
    const int panelY = 66;
    if (distanceMatrix == nullptr)
    {
        DrawRectangle(panelX, panelY, 300, 42, uiBackground);
        const string message = routeError.empty()
            ? "Press Find Routes to calculate distances" : routeError;
        DrawText(message.c_str(), panelX + 8, panelY + 12, 16, RAYWHITE);
        return;
    }

    const int labelWidth = 100;
    const int cellWidth = 100;
    const int rowHeight = 24;
    const int panelWidth = labelWidth + distanceMatrixSize * cellWidth + 16;
    const int panelHeight = 48 + distanceMatrixSize * rowHeight;
    DrawRectangle(panelX, panelY, panelWidth, panelHeight, uiBackground);
    DrawText("Route distance matrix", panelX + 8, panelY + 6, 18, RAYWHITE);

    const int tableX = panelX + 8;
    const int tableY = panelY + 54;
    for (int i = 0; i < distanceMatrixSize; i++)
    {
        const string& locationName = i == 0 ? school.name : busStops[i - 1].name;
        const int rowY = tableY + i * rowHeight;
        DrawText(locationName.c_str(), tableX, rowY, 16, RAYWHITE);

        for (int j = 0; j < distanceMatrixSize; j++)
        {
            if (i == 0)
            {
                const string& columnName = j == 0 ? school.name : busStops[j - 1].name;
                DrawText(columnName.c_str(), tableX + labelWidth + j * cellWidth,
                         tableY - rowHeight, 16, RAYWHITE);
            }

            const string distance = distanceMatrix[i][j] < 0
                ? "-"
                : to_string(distanceMatrix[i][j]);
            DrawText(distance.c_str(), tableX + labelWidth + j * cellWidth,
                     rowY, 16, RAYWHITE);
        }
    }

    string routeSummary;
    if (!routeError.empty())
        routeSummary = routeError;
    else if (!bestRoute.stopOrder.empty())
        routeSummary = "Best route cost: " + to_string(bestRoute.totalCost) +
            " | alternatives: " + to_string(bestRoute.alternatives.size());
    if (!routeSummary.empty())
        DrawText(routeSummary.c_str(), panelX + 8,
                 panelY + panelHeight + 8, 16, RAYWHITE);
}

void System::FindRoutes()
{
    routeError.clear();
    vector<MapObject> routeStops;
    routeStops.push_back(school);
    routeStops.insert(routeStops.end(), busStops.begin(), busStops.end());
    vector<string> stopNames;
    stopNames.reserve(routeStops.size());
    for (const MapObject& stop : routeStops)
        stopNames.push_back(stop.name);
    try
    {
        ValidateUniqueStopNames(stopNames);
    }
    catch (const invalid_argument& error)
    {
        routeError = error.what();
        ClearRouteStack();
        bestRoute = RouteResult();
        return;
    }

    const bool useGeographicCosts = !routeCostFunction && roads.empty() &&
        all_of(routeStops.begin(), routeStops.end(),
            [](const MapObject& stop)
            {
                return stop.hasGeoCoordinates;
            });

    if (distanceMatrix == nullptr)
    {
        if (!useGeographicCosts)
        {
            if (grid == nullptr)
                grid = new Grid(10.0f,
                    { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
            else
                grid->CreateGrid(*this);
        }

        vector<Vector2> locations;
        for (const MapObject& stop : routeStops)
        {
            locations.push_back({
                stop.x + stop.width / 2.0f,
                stop.y + stop.height / 2.0f
            });
        }

        distanceMatrixSize = (int)locations.size();
        distanceMatrix = new int*[distanceMatrixSize];
        for (int i = 0; i < distanceMatrixSize; i++)
        {
            distanceMatrix[i] = new int[distanceMatrixSize];
            for (int j = 0; j < distanceMatrixSize; j++)
                distanceMatrix[i][j] = i == j ? 0 : -1;
        }

        // Compute every directed pair; this keeps the matrix correct for
        // one-way graph costs instead of assuming symmetry.
        if (!useGeographicCosts)
        {
            for (int i = 0; i < distanceMatrixSize; i++)
            {
                for (int j = 0; j < distanceMatrixSize; j++)
                {
                    if (i == j) continue;
                    PathFinding pathFinding(grid);
                    distanceMatrix[i][j] =
                        pathFinding.FindPath(locations[i], locations[j]);
                }
            }
        }
    }

    try
    {
        if (routeCostMatrix.empty())
        {
            if (routeCostFunction)
                routeCostMatrix =
                    BuildRouteCostMatrix(distanceMatrixSize, routeCostFunction);
            else if (useGeographicCosts)
            {
                vector<RouteCoordinate> coordinates;
                coordinates.reserve(routeStops.size());
                for (const MapObject& stop : routeStops)
                    coordinates.push_back(
                        RouteCoordinate(stop.latitude, stop.longitude));
                routeCostMatrix = BuildHaversineCostMatrix(coordinates);
            }
            else
            {
                routeCostMatrix.assign(distanceMatrixSize,
                    vector<double>(distanceMatrixSize,
                        numeric_limits<double>::infinity()));
                for (int i = 0; i < distanceMatrixSize; ++i)
                    for (int j = 0; j < distanceMatrixSize; ++j)
                        if (distanceMatrix[i][j] >= 0)
                            routeCostMatrix[i][j] = distanceMatrix[i][j];
            }
        }
        bestRoute = AdaptiveRouteSolver().Solve(
            routeCostMatrix, routeStartIndex, routeOptions);
        RebuildRouteStack(routeStops, bestRoute);
    }
    catch (const exception& error)
    {
        ClearRouteStack();
        bestRoute = RouteResult();
        routeError = error.what();
    }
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
    if (!showUI) return;
    if(!IsMouseButtonPressed(MOUSE_SELECTION)) return;
    
    if (!buttons.empty() && buttons[0].IsHovered()) AddRoad(); 
    else if (buttons.size() > 1 && buttons[1].IsHovered()) AddHouse(); 
    else if (buttons.size() > 2 && buttons[2].IsHovered()) AddStop(); 
    else if (buttons.size() > 3 && buttons[3].IsHovered()) FindRoutes();
}