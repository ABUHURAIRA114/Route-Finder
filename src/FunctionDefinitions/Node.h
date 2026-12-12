#include "../Classes/Classes.h"

Node::Node(bool val , int x , int y , Vector2 worldPosition)
{
    isWalkable = val;
    this->x = x;
    this->y = y;
    this->worldPosition = worldPosition;
    parent = NULL;
    found = false;
    gCost = 0;
    hCost = 0;
}

void Node::Draw(float nodeRadius)
{
    DrawCircle(worldPosition.x, worldPosition.y, nodeRadius, color);
}