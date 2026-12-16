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