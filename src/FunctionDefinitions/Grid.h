#include "../Classes/Classes.h"


Grid::Grid(float nodeRadius, Vector2 gridWorldSize, System& sys)
    : grid(nullptr)
{
    this->nodeRadius = nodeRadius;
    nodeDiameter = nodeRadius * 2.0f;
    this->gridWorldSize = gridWorldSize;

    gridsizeX = round(gridWorldSize.x / nodeDiameter);
    gridsizeY = round(gridWorldSize.y / nodeDiameter);

    worldBottomLeft = { 0.0f, 0.0f };

    CreateGrid(sys);
};

Grid::~Grid()
{
    if (grid == nullptr) return;
    for (int x = 0; x < gridsizeX; x++)
        delete[] grid[x];
    delete[] grid;
}

void Grid::CreateGrid(System& sys)
{
    if (grid == nullptr)
    {
        grid = new GridNode*[gridsizeX];
        for (int x = 0; x < gridsizeX; x++)
            grid[x] = new GridNode[gridsizeY];
    }

    for (int x = 0; x < gridsizeX; x++)
    {
        for (int y = 0; y < gridsizeY; y++)
        {
            Vector2 worldPoint = { worldBottomLeft.x + x * nodeDiameter + nodeRadius, worldBottomLeft.y + y * nodeDiameter + nodeRadius };
            bool walkable = false;
            for (MapObject& road : sys.roads)
            {
                if (worldPoint.x >= road.x && worldPoint.x <= road.x + road.width &&
                    worldPoint.y >= road.y && worldPoint.y <= road.y + road.height)
                {
                    walkable = true;
                    break;
                }
            }

            for (const MapObject& house : sys.houses)
            {
                if (worldPoint.x >= house.x && worldPoint.x <= house.x + house.width &&
                    worldPoint.y >= house.y && worldPoint.y <= house.y + house.height)
                {
                    walkable = false;
                    break;
                }
            }

            for (const MapObject& busStop : sys.busStops)
            {
                if (worldPoint.x >= busStop.x && worldPoint.x <= busStop.x + busStop.width &&
                    worldPoint.y >= busStop.y && worldPoint.y <= busStop.y + busStop.height)
                {
                    walkable = false;
                    break;
                }
            }

            if (worldPoint.x >= sys.school.x && worldPoint.x <= sys.school.x + sys.school.width &&
                worldPoint.y >= sys.school.y && worldPoint.y <= sys.school.y + sys.school.height)
                walkable = false;

            grid[x][y] = GridNode(walkable, x, y, worldPoint);
        }
    }
}

GridNode* Grid::GridNodeFromWorldPosition(Vector2 worldPosition)
{
    float percentX = (worldPosition.x - worldBottomLeft.x) / gridWorldSize.x;
    float percentY = (worldPosition.y - worldBottomLeft.y) / gridWorldSize.y;
    percentX = fmax(0.0f, fmin(1.0f, percentX));
    percentY = fmax(0.0f, fmin(1.0f, percentY));

    int x = round((gridsizeX - 1) * percentX);
    int y = round((gridsizeY - 1) * percentY);
    return &grid[x][y]; 
}

GridNode* Grid::ClosestWalkableGridNode(Vector2 worldPosition)
{
    GridNode* closest = nullptr;
    float closestDistanceSquared = numeric_limits<float>::max();

    for (int x = 0; x < gridsizeX; x++)
    {
        for (int y = 0; y < gridsizeY; y++)
        {
            GridNode* node = &grid[x][y];
            if (!node->isWalkable) continue;

            const float dx = node->worldPosition.x - worldPosition.x;
            const float dy = node->worldPosition.y - worldPosition.y;
            const float distanceSquared = dx * dx + dy * dy;
            if (distanceSquared < closestDistanceSquared)
            {
                closest = node;
                closestDistanceSquared = distanceSquared;
            }
        }
    }

    return closest;
}

vector<GridNode*> Grid::GridNodeNeighbors(GridNode* node)
{
    vector<GridNode*> neighbors;

    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            if (x == 0 && y == 0) continue;

            int checkX = node->x + x;
            int checkY = node->y + y;

            if (checkX >= 0 && checkX < gridsizeX && checkY >= 0 && checkY < gridsizeY)
            {
                neighbors.push_back(&grid[checkX][checkY]);
            }
        }
    }

    return neighbors;
}
