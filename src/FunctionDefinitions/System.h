#include "../Classes/Classes.h"
#include <algorithm>

void System::Start()
{
    saveSystem.LoadScene(*this);
    bus = Bus(
        {school.x + (school.width - 60.0f) / 2.0f,
         school.y + (school.height - 30.0f) / 2.0f},
        {60.0f, 30.0f}, 30.0f);
    sendingBus = false;
    routesFound = false;

    Color darkYellow = {204, 204, 0, 255};
    buttons.emplace_back("Road", 20, 16, 100, 36, GRAY);
    buttons.emplace_back("House", 130, 16, 100, 36, ORANGE);
    buttons.emplace_back("Bus Stop", 240, 16, 110, 36, darkYellow);
    buttons.emplace_back("Find Routes", 360, 16, 125, 36, GREEN);
    buttons.emplace_back("Quit", GetScreenWidth() - 120, 16, 100, 36, RED);
    buttons.emplace_back("Assign Houses", 495, 16, 150, 36, DARKPURPLE);
    buttons.emplace_back("Send Bus", 660, 16, 110, 36, YELLOW);

    grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
}

System::~System()
{
    ClearDistanceMatrix();
    delete grid;
}

void System::ClearDistanceMatrix()
{
    pathList.Clear();
    followedPath.clear();
    bus.path.Clear();
    bus.position = bus.initPos;
    bus.currTarget = bus.position;
    sendingBus = false;
    routesFound = false;
    if (distanceMatrix == nullptr)
    {
        distanceMatrixSize = 0;
        return;
    }

    for (int i = 0; i < distanceMatrixSize; i++)
        delete[] distanceMatrix[i];

    delete[] distanceMatrix;
    distanceMatrix = nullptr;
    distanceMatrixSize = 0;
}

void System::AddRoad()
{
    ClearHouseAssignments();

    int count = roads.size();
    roads.emplace_back("Road " + to_string(count + 1),
                       550.0f + (count % 4) * 240.0f,
                       120.0f + (count / 4) * 100.0f,
                       200.0f, 50.0f, GRAY);
    undoStack.Push(UNDO_ADD, OBJ_ROAD, (int)roads.size() - 1, roads.back());
    selected = &roads.back();
    ClearDistanceMatrix();
}

void System::AddHouse()
{
    ClearHouseAssignments();

    int count = houses.size();
    houses.emplace_back("House " + to_string(count + 1),
                        550.0f + (count % 6) * 150.0f,
                        200.0f + (count / 6) * 120.0f,
                        90.0f, 90.0f, ORANGE);
    undoStack.Push(UNDO_ADD, OBJ_HOUSE, (int)houses.size() - 1, houses.back());
    selected = &houses.back();
}

void System::AddStop()
{
    ClearHouseAssignments();

    int count = busStops.size();
    Color darkYellow = {204, 204, 0, 255};
    busStops.emplace_back("Bus Stop " + to_string(count + 1),
                          550.0f + (count % 6) * 150.0f,
                          200.0f + (count / 6) * 150.0f,
                          70.0f, 120.0f, darkYellow);
    undoStack.Push(UNDO_ADD, OBJ_STOP, (int)busStops.size() - 1, busStops.back());
    selected = &busStops.back();
    ClearDistanceMatrix();
}

void System::DeleteSelected()
{
    if (!selected) return;
    ClearHouseAssignments();

    string selectedName = selected->name;
    vector<MapObject>* objects = nullptr;

    if (selectedName.rfind("Road ", 0) == 0) objects = &roads;
    else if (selectedName.rfind("House ", 0) == 0) objects = &houses;
    else if (selectedName.rfind("Bus Stop ", 0) == 0) objects = &busStops;

    if (!objects) return;

        int type, index;
    if (FindObject(selected, type, index))
        undoStack.Push(UNDO_DELETE, type, index, *selected);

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
    bool controlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    if (controlDown && IsKeyPressed(KEY_H))
        showUI = !showUI;
    if (controlDown && IsKeyPressed(KEY_J))
        showGraph = !showGraph;

    if (controlDown && IsKeyPressed(KEY_X))
        saveSystem.SaveScene(*this);
    if (controlDown && IsKeyPressed(UNDO_KEY))
        Undo();

    ButtonHandle();
    SelectionHandle();

    if (IsKeyPressed(KEY_DELETE)) DeleteSelected();

    MoveObject();
    if (sendingBus)
    {
        bus.Update(GetFrameTime());
        if (bus.path.IsEmpty() &&
            fabs(bus.position.x - bus.currTarget.x) <= 1.0f &&
            fabs(bus.position.y - bus.currTarget.y) <= 1.0f)
            sendingBus = false;
    }
}

void System::MoveObject()
{
       if (!selected)
    {
        wasChanging = false;
        return;
    }
    oldX = selected->x;
    oldY = selected->y;
    oldWidth = selected->width;
    oldHeight = selected->height;
    MapObject before = *selected;

    float movement = 200.0f * GetFrameTime();
    float scaling = 100.0f * GetFrameTime();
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

    bool affectsRoutes = selected == &school ||
        selected->name.rfind("Road ", 0) == 0 ||
        selected->name.rfind("Bus Stop ", 0) == 0;
    if (affectsRoutes &&
        (selected->x != oldX || selected->y != oldY ||
         selected->width != oldWidth || selected->height != oldHeight))
        ClearDistanceMatrix();
        
    if (selected->x != oldX || selected->y != oldY ||
        selected->width != oldWidth || selected->height != oldHeight)
        ClearHouseAssignments();
        bool changed = selected->x != oldX || selected->y != oldY ||
        selected->width != oldWidth || selected->height != oldHeight;

    if (changed && !wasChanging)
    {
        int type, index;
        if (FindObject(selected, type, index))
            undoStack.Push(UNDO_CHANGE, type, index, before);
    }
    wasChanging = changed;
}

void System::Draw()    //void DrawRectangle(int posX, int posY, int width, int height, Color color);  
{
    for (auto& road : roads) DrawRectangle(road.x, road.y, road.width, road.height, road.color);

    for (auto& house : houses) DrawRectangle(house.x, house.y, house.width, house.height, house.color);

    for (auto& stop : busStops) DrawRectangle(stop.x, stop.y, stop.width, stop.height, stop.color);

    DrawRectangle(school.x, school.y, school.width, school.height, school.color);
    bus.Draw();

    for (Vector2 point : followedPath) DrawCircleV(point, 4.0f, RED);

    if (showGraph)
    {
        for (int i = 0; i < (int)houseStopIndex.size() && i < (int)houses.size(); i++)
        {
            if (houseStopIndex[i] < -1 || houseStopIndex[i] >= (int)busStops.size()) continue;

            MapObject& house = houses[i];
            MapObject& destination = houseStopIndex[i] == -1
                ? school
                : busStops[houseStopIndex[i]];

            DrawLineEx(
                {destination.x + destination.width / 2.0f, destination.y + destination.height / 2.0f},
                {house.x + house.width / 2.0f, house.y + house.height / 2.0f},
                4.0f, DARKPURPLE);
        }
    }
    
    if (!showUI) return;

    Color uiBackground = {80, 80, 80, 255};
    DrawRectangle(0, 0, GetScreenWidth(), 60, uiBackground);
    for (size_t i = 0; i < buttons.size(); ++i)
    {
        if (i != 6 || routesFound)
            buttons[i].Draw();
    }

    int panelX = 12;
    int panelY = 66;
    if (distanceMatrix == nullptr)
    {
        DrawRectangle(panelX, panelY, 300, 42, uiBackground);
        DrawText("Press Find Routes to calculate distances", panelX + 8, panelY + 12, 16, RAYWHITE);
    }
    else
    {
        int labelWidth = 100;
        int cellWidth = 100;
        int rowHeight = 24;
        int panelWidth = labelWidth + distanceMatrixSize * cellWidth + 16;
        int panelHeight = 48 + distanceMatrixSize * rowHeight;
        DrawRectangle(panelX, panelY, panelWidth, panelHeight, uiBackground);
        DrawText("Route distance matrix", panelX + 8, panelY + 6, 18, RAYWHITE);

        int tableX = panelX + 8;
        int tableY = panelY + 54;
        for (int i = 0; i < distanceMatrixSize; i++)
        {
            string& locationName = i == 0 ? school.name : busStops[i - 1].name;
            int rowY = tableY + i * rowHeight;
            DrawText(locationName.c_str(), tableX, rowY, 16, RAYWHITE);

            for (int j = 0; j < distanceMatrixSize; j++)
            {
                if (i == 0)
                {
                    string& columnName = j == 0 ? school.name : busStops[j - 1].name;
                    DrawText(columnName.c_str(), tableX + labelWidth + j * cellWidth,
                             tableY - rowHeight, 16, RAYWHITE);
                }

                string distance = distanceMatrix[i][j] < 0
                    ? "-" : to_string(distanceMatrix[i][j]);
                DrawText(distance.c_str(), tableX + labelWidth + j * cellWidth, rowY, 16, RAYWHITE);
            }
        }
    }

    int countPanelWidth = 230;
    int countRowHeight = 22;
    int countPanelHeight = 34 + (int)busStopHouseCounts.size() * countRowHeight;
    int countPanelX = max(8, GetScreenWidth() - countPanelWidth - 12);
    int countPanelY = max(66, GetScreenHeight() - countPanelHeight - 12);
    DrawRectangle(countPanelX, countPanelY, countPanelWidth, countPanelHeight, uiBackground);
    DrawText("Houses per bus stop", countPanelX + 8, countPanelY + 6, 18, RAYWHITE);
    for (int i = 0; i < (int)busStopHouseCounts.size(); i++)
    {
        string label = busStopHouseCounts[i].first + ": " +
            to_string(busStopHouseCounts[i].second);
        DrawText(label.c_str(), countPanelX + 8, countPanelY + 30 + i * countRowHeight, 16, RAYWHITE);
    }
}

void System::FindRoutes()
{
    ClearDistanceMatrix();
    if (grid == nullptr)
        grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
    else
        grid->CreateGrid(*this);

    vector<Vector2> locations;
    locations.push_back({
        school.x + school.width / 2.0f,
        school.y + school.height / 2.0f
    });

    for (MapObject& stop : busStops)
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

    for (int i = 0; i < distanceMatrixSize; i++)
    {
        for (int j = i + 1; j < distanceMatrixSize; j++)
        {
            PathFinding pathFinding(grid);
            int distance = pathFinding.FindPath(locations[i], locations[j]);
            distanceMatrix[i][j] = distance;
            distanceMatrix[j][i] = distance;
        }
    }

    FollowPath();
    routesFound = !followedPath.empty();
}
void System::FollowPath()
{
    pathList.Clear();
    followedPath.clear();
    if (distanceMatrix == nullptr || distanceMatrixSize == 0) return;

    if (distanceMatrixSize == 1)
    {
        pathList.Push(&school);
        pathList.Push(&school);
    }
    else
    {
        vector<int> stopOrder;
        for (int i = 1; i < distanceMatrixSize; i++)
            stopOrder.push_back(i);

        int bestDistance = 1e9;
        vector<int> bestOrder;
        do
        {
            int totalDistance = 0;
            int previous = 0;
            bool reachable = true;

            for (int stop : stopOrder)
            {
                int distance = distanceMatrix[previous][stop];
                if (distance < 0 || totalDistance > bestDistance - distance)
                {
                    reachable = false;
                    break;
                }

                totalDistance += distance;
                previous = stop;
            }

            if (reachable)
            {
                int returnDistance = distanceMatrix[previous][0];
                if (returnDistance < 0 || totalDistance > bestDistance - returnDistance)
                    reachable = false;
                else
                    totalDistance += returnDistance;
            }

            if (reachable && totalDistance < bestDistance)
            {
                bestDistance = totalDistance;
                bestOrder = stopOrder;
            }
        }
        while (next_permutation(stopOrder.begin(), stopOrder.end()));

        if (bestOrder.empty()) return;

        pathList.Push(&school);
        for (int i = (int)bestOrder.size() - 1; i >= 0; i--)
            pathList.Push(&busStops[bestOrder[i] - 1]);
        pathList.Push(&school);
    }

    if (pathList.count < 2) return;

    PathNode* pathNode = pathList.head;
    MapObject* current = pathNode->mapObject;
    pathNode = pathNode->next;
    while (pathNode != nullptr)
    {
        MapObject* next = pathNode->mapObject;
        if (current == nullptr || next == nullptr)
        {
            pathList.Clear();
            followedPath.clear();
            return;
        }

        Vector2 start = {
            current->x + current->width / 2.0f,
            current->y + current->height / 2.0f
        };
        Vector2 end = {
            next->x + next->width / 2.0f,
            next->y + next->height / 2.0f
        };

        PathFinding pathFinding(grid);
        if (pathFinding.FindPath(start, end) < 0)
        {
            pathList.Clear();
            followedPath.clear();
            return;
        }

        GridNode* endNode = grid->GridNodeFromWorldPosition(end);
        if (!endNode->isWalkable)
            endNode = grid->ClosestWalkableGridNode(end);

        // parents go from end back to start, so collect and then reverse
        vector<Vector2> segment;
        for (GridNode* node = endNode; node != nullptr; node = node->parent)
            segment.push_back(node->worldPosition);

        reverse(segment.begin(), segment.end());
        followedPath.insert(followedPath.end(), segment.begin(), segment.end());

        current = next;
        pathNode = pathNode->next;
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
    else if (buttons.size() > 5 && buttons[5].IsHovered()) AssignHouses();
    else if (routesFound && buttons.size() > 6 && buttons[6].IsHovered())
    {
        bus.path.Clear();
        bus.position = bus.initPos;
        bus.currTarget = bus.position;
        for (Vector2 point : followedPath) bus.path.Enqueue(point);

        bus.busStopTargets.Clear();
        vector<Vector2> stopTargets;
        for (MapObject& stop : busStops)
        {
            Vector2 stopCenter = {
                stop.x + stop.width / 2.0f,
                stop.y + stop.height / 2.0f
            };
            GridNode* closestNode = grid->ClosestWalkableGridNode(stopCenter);
            if (closestNode == nullptr) continue;

            bool alreadyAdded = false;
            for (Vector2& target : stopTargets)
            {
                if (fabs(target.x - closestNode->worldPosition.x) <= 1.0f &&
                    fabs(target.y - closestNode->worldPosition.y) <= 1.0f)
                {
                    alreadyAdded = true;
                    break;
                }
            }
            if (!alreadyAdded)
                stopTargets.push_back(closestNode->worldPosition);
        }

        vector<pair<int, Vector2>> routeOrderedTargets;
        for (Vector2& target : stopTargets)
        {
            int closestRouteIndex = 0;
            float closestDistanceSquared = 1e9f;
            for (int i = 0; i < (int)followedPath.size(); i++)
            {
                float dx = target.x - followedPath[i].x;
                float dy = target.y - followedPath[i].y;
                float distanceSquared = dx * dx + dy * dy;
                if (distanceSquared < closestDistanceSquared)
                {
                    closestDistanceSquared = distanceSquared;
                    closestRouteIndex = i;
                }
            }
            routeOrderedTargets.push_back({closestRouteIndex, target});
        }

        sort(routeOrderedTargets.begin(), routeOrderedTargets.end(),
             [](const pair<int, Vector2>& first, const pair<int, Vector2>& second)
             {
                 return first.first < second.first;
             });

        bus.busStopTargets.Clear();
        for (int i = (int)routeOrderedTargets.size() - 1; i >= 0; i--)
        {
            Vector2 target = routeOrderedTargets[i].second;
            bus.busStopTargets.Push(target);
        }

        bus.Start();
        sendingBus = true;
    }
}


void System::ClearHouseAssignments()
{
    housePaths.clear();
    houseStopIndex.clear();
    busStopHouseCounts.clear();
}

void System::AssignHouses()
{
    ClearHouseAssignments();

    for (MapObject& stop : busStops)
        busStopHouseCounts.emplace_back(stop.name, 0);

    if (houses.empty()) return;

    if (grid == nullptr)
        grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
    else
        grid->CreateGrid(*this);

    for (int i = 0; i < (int)houses.size(); i++)
    {
        Vector2 houseCenter = {
            houses[i].x + houses[i].width / 2.0f,
            houses[i].y + houses[i].height / 2.0f
        };

        int bestDistance = -1;
        int bestStop = -2;
        vector<Vector2> bestPath;

        for (int j = 0; j < (int)busStops.size(); j++)
        {
            Vector2 stopCenter = {
                busStops[j].x + busStops[j].width / 2.0f,
                busStops[j].y + busStops[j].height / 2.0f
            };

            PathFinding pathFinding(grid);
            int distance = pathFinding.FindPath(houseCenter, stopCenter);
            if (distance < 0) continue;

            if (bestStop == -2 || distance < bestDistance)
            {
                bestDistance = distance;
                bestStop = j;

                // copy the path now, the next FindPath call will overwrite the parents
                bestPath.clear();
                GridNode* endNode = grid->GridNodeFromWorldPosition(stopCenter);
                if (!endNode->isWalkable)
                    endNode = grid->ClosestWalkableGridNode(stopCenter);
                for (GridNode* node = endNode; node != nullptr; node = node->parent)
                    bestPath.push_back(node->worldPosition);
            }
        }

        Vector2 schoolCenter = {
            school.x + school.width / 2.0f,
            school.y + school.height / 2.0f
        };
        PathFinding schoolPathFinding(grid);
        int schoolDistance = schoolPathFinding.FindPath(houseCenter, schoolCenter);
        if (schoolDistance >= 0 && (bestStop == -2 || schoolDistance < bestDistance))
        {
            bestStop = -1;
            bestPath.clear();
            GridNode* schoolNode = grid->GridNodeFromWorldPosition(schoolCenter);
            if (!schoolNode->isWalkable)
                schoolNode = grid->ClosestWalkableGridNode(schoolCenter);
            for (GridNode* node = schoolNode; node != nullptr; node = node->parent)
                bestPath.push_back(node->worldPosition);
        }

        houseStopIndex.push_back(bestStop);   // -1 means no reachable stop
        housePaths.push_back(bestPath);
        if (bestStop >= 0)
            busStopHouseCounts[bestStop].second++;
    }

    if (busStopHouseCounts.size() > 1)
        QuickSortBusStopHouseCounts(0, (int)busStopHouseCounts.size() - 1);
}

void System::QuickSortBusStopHouseCounts(int low, int high)
{
    int left = low;
    int right = high;
    int pivot = busStopHouseCounts[low + (high - low) / 2].second;

    while (left <= right)
    {
        while (busStopHouseCounts[left].second > pivot) left++;
        while (busStopHouseCounts[right].second < pivot) right--;

        if (left <= right)
        {
            swap(busStopHouseCounts[left], busStopHouseCounts[right]);
            left++;
            right--;
        }
    }

    if (low < right) QuickSortBusStopHouseCounts(low, right);
    if (left < high) QuickSortBusStopHouseCounts(left, high);
}


vector<MapObject>* System::ListOfType(int type)
{
    if (type == OBJ_ROAD) return &roads;
    if (type == OBJ_HOUSE) return &houses;
    if (type == OBJ_STOP) return &busStops;
    return nullptr;
}

// finds which list the object is in and at what index
bool System::FindObject(MapObject* target, int& type, int& index)
{
    if (target == &school)
    {
        type = OBJ_SCHOOL;
        index = 0;
        return true;
    }

    for (int i = 0; i < (int)roads.size(); i++)
        if (&roads[i] == target) { type = OBJ_ROAD; index = i; return true; }

    for (int i = 0; i < (int)houses.size(); i++)
        if (&houses[i] == target) { type = OBJ_HOUSE; index = i; return true; }

    for (int i = 0; i < (int)busStops.size(); i++)
        if (&busStops[i] == target) { type = OBJ_STOP; index = i; return true; }

    return false;
}

void System::Undo()
{
    if (undoStack.IsEmpty()) return;

    UndoNode* node = undoStack.top;
    vector<MapObject>* objects = ListOfType(node->objectType);

    // vector contents move around, so old pointers are not safe anymore
    selected = nullptr;

    if (node->action == UNDO_ADD)
    {
        if (objects != nullptr && node->index < (int)objects->size())
            objects->erase(objects->begin() + node->index);
    }
    else if (node->action == UNDO_DELETE)
    {
        if (objects != nullptr && node->index <= (int)objects->size())
            objects->insert(objects->begin() + node->index, node->object);
    }
    else if (node->action == UNDO_CHANGE)
    {
        if (node->objectType == OBJ_SCHOOL)
            school = node->object;
        else if (objects != nullptr && node->index < (int)objects->size())
            (*objects)[node->index] = node->object;
    }

    if (node->objectType != OBJ_HOUSE)
        ClearDistanceMatrix();
    ClearHouseAssignments();   // delete this line if you have not added the house assignment feature

    undoStack.Pop();
}