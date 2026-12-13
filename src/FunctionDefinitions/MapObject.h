#include "../Classes/Classes.h"

MapObject::MapObject(string name, float x, float y, float width, float height, Color c)
    : BoxObject(name, x, y, width, height, c),
      latitude(0.0), longitude(0.0), hasGeoCoordinates(false),
      routeTotalCost(0.0), routeLegCost(0.0), routeSequence(0) {}

void MapObject::SetGeoCoordinates(double latitude, double longitude)
{
    const RouteCoordinate coordinates(latitude, longitude);
    HaversineDistanceMeters(coordinates, coordinates);
    this->latitude = latitude;
    this->longitude = longitude;
    hasGeoCoordinates = true;
}

void MapObject::Update()
{
}
