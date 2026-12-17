#include "../Classes/Classes.h" 

bool InProximity(float x, float y, float del)
{
    return fabs(x - y) <= del;
}

void Bus::Start()
{
    position = initPos;
    currTarget = path.IsEmpty() ? position : path.Dequeue();
}

void Bus::Update (float dT)
{
    if (InProximity(position.x, currTarget.x, .01f) &&
        InProximity(position.y, currTarget.y, .01f))
    { 
        currTarget = path.Dequeue(); 
    }

    position = Vector2Lerp(position, currTarget, speed * dT);
}

void Bus::Draw()
{
    DrawRectangle(position.x, position.y, dimensions.x, dimensions.y, YELLOW);
}