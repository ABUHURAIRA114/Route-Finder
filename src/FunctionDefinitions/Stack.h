#include "../Classes/Classes.h"

Stack::~Stack()
{
    Clear();
}

void Stack::Push(Vector2& item)
{
    if (topIndex + 1 >= capacity)
    {
        const int newCapacity = capacity == 0 ? 16 : capacity * 2;
        Vector2* resizedItems = new Vector2[newCapacity];

        for (int i = 0; i <= topIndex; i++)
            resizedItems[i] = items[i];

        delete[] items;
        items = resizedItems;
        capacity = newCapacity;
    }

    items[++topIndex] = item;
}

Vector2 Stack::Pop()
{
    if (IsEmpty()) return {0.0f, 0.0f};
    return items[topIndex--];
}

Vector2 Stack::Peek() const
{
    if (IsEmpty()) return {0.0f, 0.0f};
    return items[topIndex];
}

void Stack::Clear()
{
    delete[] items;
    items = nullptr;
    topIndex = -1;
    capacity = 0;
}
