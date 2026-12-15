#include "../Classes/Classes.h"

void PathList::Push(MapObject* mapObject)
{
    head = new PathNode(mapObject, head);
    count++;
}

void PathList::Clear()
{
    while (head != nullptr)
    {
        PathNode* next = head->next;
        delete head;
        head = next;
    }

    count = 0;
}