#include "../Classes/Classes.h"

void PathStack::Push(Node* val)
{
    head = new PathNode(val, head);
    count++;
}

Node* PathStack::Pop()
{
    if (head == nullptr) return nullptr;

    Node* node = head->node;
    PathNode* oldHead = head;
    head = head->next;

    delete oldHead;
    count--;

    return node;
}

void PathStack::Clear()
{
    while (head != nullptr)
    {
        PathNode* next = head->next;
        delete head;
        head = next;
    }

    count = 0;
}