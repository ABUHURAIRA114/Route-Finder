#include "../Classes/Classes.h"

MapObject::MapObject(string name, float x, float y, float width, float height, Color c)
    :  BoxObject(name, x, y, width, height, c) {}

void MapObject::Update()
{
    isSelected = IsClicked();
}
