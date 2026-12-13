#include "../Classes/Classes.h"

Node::Node(bool val , int x , int y , Vector2 worldPosition)
{
    isWalkable = val;
    this->x = x;
    this->y = y;
    this->worldPosition = worldPosition;
    parent = NULL;
    heapEntry = nullptr;
    found = false;
    gCost = 0;
    hCost = 0;
}

void Node::Draw(float nodeRadius)
{
    const Node* current = this;
    while (current != nullptr)
    {
        DrawCircleV(current->worldPosition, nodeRadius, current->color);
        current = current->parent;
    }
}