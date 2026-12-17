#include "../Classes/Classes.h" 

bool InProximity(float x, float y, float del)
{
    return fabs(x - y) <= del;
}

void Bus::NextTarget()
{
    if (!path.IsEmpty()) currTarget = path.Dequeue();

    if (!busStopTargets.IsEmpty())
    {
        Vector2 stopTarget = busStopTargets.Peek();
        approachingBusStop =
            InProximity(currTarget.x, stopTarget.x, 1.0f) &&
            InProximity(currTarget.y, stopTarget.y, 1.0f);
    }
    else
    {
        approachingBusStop = false;
    }
}

void Bus::Start()
{
    position = initPos;
    currTarget = position;
    stopTimer = 0.0f;
    isStopped = false;
    NextTarget();
}

void Bus::Update(float dT)
{
    if (isStopped)
    {
        stopTimer -= dT;
        if (stopTimer > 0.0f) return;

        isStopped = false;
        if (!busStopTargets.IsEmpty())
            busStopTargets.Pop();
        NextTarget();
        return;
    }

    if (InProximity(position.x, currTarget.x, .01f) &&
        InProximity(position.y, currTarget.y, .01f))
    {
        if (approachingBusStop)
        {
            stopTimer = stopDuration;
            isStopped = true;
            return;
        }
        NextTarget();
    }

    float directionX = currTarget.x - position.x;
    float directionY = currTarget.y - position.y;
    if (directionX != 0.0f || directionY != 0.0f)
        rotation = atan2f(directionY, directionX) * RAD2DEG;

    position = Vector2Lerp(position, currTarget, speed * dT);
}

void Bus::Draw()
{
    Rectangle rectangle = { position.x, position.y, dimensions.x, dimensions.y };
    Vector2 origin = { dimensions.x / 2.0f, dimensions.y / 2.0f };
    DrawRectanglePro(rectangle, origin, rotation, YELLOW);
}