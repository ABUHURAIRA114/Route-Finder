#include "../Classes/Classes.h"

void System::ClearHouseAssignments()
{
    housePaths.clear();
    houseStopIndex.clear();
}

void System::AssignHouses()
{
    ClearHouseAssignments();
    if (houses.empty() || busStops.empty()) return;

    if (grid == nullptr)
        grid = new Grid(10.0f, { (float)GetScreenWidth(), (float)GetScreenHeight() }, *this);
    else
        grid->CreateGrid(*this);

    for (int i = 0; i < (int)houses.size(); i++)
    {
        const Vector2 houseCenter = {
            houses[i].x + houses[i].width / 2.0f,
            houses[i].y + houses[i].height / 2.0f
        };

        int bestDistance = -1;
        int bestStop = -1;
        vector<Vector2> bestPath;

        for (int j = 0; j < (int)busStops.size(); j++)
        {
            const Vector2 stopCenter = {
                busStops[j].x + busStops[j].width / 2.0f,
                busStops[j].y + busStops[j].height / 2.0f
            };

            PathFinding pathFinding(grid);
            int distance = pathFinding.FindPath(houseCenter, stopCenter);
            if (distance < 0) continue;

            if (bestStop == -1 || distance < bestDistance)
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

        houseStopIndex.push_back(bestStop);   // -1 means no reachable stop
        housePaths.push_back(bestPath);
    }
}