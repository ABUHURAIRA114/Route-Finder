#include "../Classes/Classes.h"

void UndoStack::Push(int action, int objectType, int index, const MapObject& object)
{
    top = new UndoNode(action, objectType, index, object, top);
    count++;
}

void UndoStack::Pop()
{
    if (top == nullptr) return;

    UndoNode* next = top->next;
    delete top;
    top = next;
    count--;
}

void UndoStack::Clear()
{
    while (top != nullptr)
        Pop();
}

UndoStack::~UndoStack() { Clear(); }