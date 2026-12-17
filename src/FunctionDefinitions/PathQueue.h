#include "../Classes/Classes.h"

void PathQueue::Enqueue(Vector2& point)
{
    if (path == nullptr || totalSize == 0)
    {
        totalSize = 16;
        path = new Vector2[totalSize];
        front = -1;
        rear = -1;
    }

    if (IsFull())
    {
        const int newSize = totalSize * 2;
        Vector2* resizedPath = new Vector2[newSize];
        const int itemCount = front <= rear
            ? rear - front + 1
            : totalSize - front + rear + 1;

        int index = front;
        for (int i = 0; i < itemCount; ++i)
        {
            resizedPath[i] = path[index];
            index = (index + 1) % totalSize;
        }

        delete[] path;
        path = resizedPath;
        totalSize = newSize;
        front = 0;
        rear = itemCount - 1;
    }

    if (IsEmpty())
    {
        front = 0;
        rear = 0;
        path[rear] = point;
        return;
    }

    rear = (rear + 1) % totalSize;
    path[rear] = point;
}

void PathQueue::Clear()
{
    delete[] path;
    path = nullptr;
    front = -1;
    rear = -1;
    totalSize = 0;
}

Vector2 PathQueue::Dequeue()
{
    Vector2 emptyPoint = { 0.0f, 0.0f };
    if (IsEmpty()) return emptyPoint;

    Vector2 point = path[front];
    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else front = (front + 1) % totalSize;

    return point;
}