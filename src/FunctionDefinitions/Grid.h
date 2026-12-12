#include "../Classes/Classes.h"


Grid::Grid(float nodeRadius, Vector2 gridWorldSize, System& sys)
{
    this->nodeRadius = nodeRadius;
    nodeDiameter = nodeRadius * 2.0f;
    this->gridWorldSize = gridWorldSize;

    gridsizeX = round(gridWorldSize.x / nodeDiameter);
    gridsizeY = round(gridWorldSize.y / nodeDiameter);

    worldBottomLeft = { -gridWorldSize.x / 2.0f, -gridWorldSize.y / 2.0f };

    CreateGrid(sys);

};

void Grid::CreateGrid(System& sys)
{
    grid = new Node * [gridsizeX];
    for (int x = 0; x < gridsizeX; x++)
    {
        grid[x] = new Node[gridsizeY];
        for (int y = 0; y < gridsizeY; y++)
        {
            Vector2 worldPoint = { worldBottomLeft.x + x * nodeDiameter + nodeRadius, worldBottomLeft.y + y * nodeDiameter + nodeRadius };
            bool wakable = false;
            for ( MapObject& road : sys.roads)
            {
                if (worldPoint.x >= road.x && worldPoint.x <= road.x + road.width &&
                    worldPoint.y >= road.y && worldPoint.y <= road.y + road.height)
                {

                    wakable = true;
                    break;
                }
            }
            grid[x][y] = Node(wakable, x, y, worldPoint);
        }
    }
}

Node* Grid::NodeFromWorldPosition(Vector2 worldPosition)
{
    float percentX = (worldPosition.x - worldBottomLeft.x) / gridWorldSize.x;
    float percentY = (worldPosition.y - worldBottomLeft.y) / gridWorldSize.y;
    percentX = fmax(0.0f, fmin(1.0f, percentX));
    percentY = fmax(0.0f, fmin(1.0f, percentY));

    int x = round((gridsizeX - 1) * percentX);
    int y = round((gridsizeY - 1) * percentY);
    return &grid[x][y]; 
}

vector<Node*> Grid::NodeNeighbors(Node* node)
{
    vector<Node*> neighbors;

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
