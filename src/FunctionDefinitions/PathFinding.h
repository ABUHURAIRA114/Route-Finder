#include "../Classes/Classes.h"

static int GetDist(Node* node1, Node* node2)
{
    int xDist = abs(node2->x - node1->x);
    int yDist = abs(node2->y - node1->y);

    return 14 * min(xDist, yDist) + 10 * (max(xDist, yDist) - min(xDist, yDist));
}

int PathFinding::FindPath(Vector2 start, Vector2 end)
{
    path.Clear();
    if (grid == nullptr) return -1;

    Node* startNode = grid->NodeFromWorldPosition(start);
    Node* endNode = grid->NodeFromWorldPosition(end);
    if (!startNode->isWalkable) startNode = grid->ClosestWalkableNode(start);
    if (!endNode->isWalkable) endNode = grid->ClosestWalkableNode(end);

    if (startNode == nullptr || endNode == nullptr) return -1;

    for (int x = 0; x < grid->gridsizeX; x++)
    {
        for (int y = 0; y < grid->gridsizeY; y++)
        {
            Node* node = &grid->grid[x][y];
            node->gCost = numeric_limits<int>::max();
            node->hCost = 0;
            node->parent = nullptr;
        }
    }

    Heap open;
    unordered_set<Node*> closed;

    startNode->gCost = 0;
    startNode->hCost = GetDist(startNode, endNode);
    open.Add(startNode);

    while (!open.IsEmpty())
    {
        Node* current = open.RemoveFirst();
        closed.insert(current);

        if (current == endNode)
        {
            RetracePath(startNode, endNode);
            return endNode->gCost;
        }

        for (Node* neighbour : grid->NodeNeighbors(current))
        {
            if (!neighbour->isWalkable || closed.find(neighbour) != closed.end())
                continue;

            const int dx = abs(neighbour->x - current->x);
            const int dy = abs(neighbour->y - current->y);

            if (dx == 1 && dy == 1 &&
                (!grid->grid[current->x + (neighbour->x - current->x)][current->y].isWalkable ||
                 !grid->grid[current->x][current->y + (neighbour->y - current->y)].isWalkable))
                continue;

            int newMovCost = current->gCost + GetDist(current, neighbour);

            if (newMovCost < neighbour->gCost)
            {
                neighbour->gCost = newMovCost;
                neighbour->hCost = GetDist(neighbour, endNode);
                neighbour->parent = current;

                if (open.Contains(neighbour))
                    open.UpdateItem(neighbour);
                else
                    open.Add(neighbour);
            }
        }

    }

    return -1;
}

void PathFinding::RetracePath(Node* start, Node* end)
{
    path.Clear();
    Node* currentNode = end;

    while (currentNode != start)
    {
        if (currentNode == nullptr)
        {
            path.Clear();
            return;
        }
        path.Push(currentNode);
        currentNode = currentNode->parent;
    }
    path.Push(start);
}
