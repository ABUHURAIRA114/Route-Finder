#pragma once

#include "../Classes/Classes.h"
#include <fstream>
#include <sstream>

void SaveSystem::SaveScene(System& system)
{
    std::ofstream file("scene.txt");
    if (!file) return;

    auto writeObjects = [&file](const vector<MapObject>& objects)
    {
        for (const auto& o : objects)
        {
            file << '"' << o.name << "\" "
                 << o.x << ' ' << o.y << ' ' << o.width << ' ' << o.height << ' '
                 << (int)o.color.r << ' ' << (int)o.color.g << ' '
                 << (int)o.color.b << ' ' << (int)o.color.a << ' '
                 << o.hasGeoCoordinates << ' ' << o.latitude << ' '
                 << o.longitude << '\n';
        }
    };

    const MapObject& school = system.school;
    file << '"' << school.name << "\" "
         << school.x << ' ' << school.y << ' ' << school.width << ' ' << school.height << ' '
         << (int)school.color.r << ' ' << (int)school.color.g << ' '
         << (int)school.color.b << ' ' << (int)school.color.a << ' '
         << school.hasGeoCoordinates << ' ' << school.latitude << ' '
         << school.longitude << '\n';

    writeObjects(system.roads);
    writeObjects(system.houses);
    writeObjects(system.busStops);
}

void SaveSystem::LoadScene(System& system)
{
    std::ifstream file("scene.txt");
    if (!file) return;

    system.roads.clear();
    system.houses.clear();
    system.busStops.clear();
    system.selected = nullptr;

    system.ClearDistanceMatrix();
    string line;
    string name;
    float x, y, width, height;
    int r, g, b, a;
    int hasGeoCoordinates;
    double latitude, longitude;

    while (std::getline(file, line))
    {
        std::istringstream row(line);
        row.ignore(1);
        if (!std::getline(row, name, '"') ||
            !(row >> x >> y >> width >> height >> r >> g >> b >> a))
            continue;

        Color color = { (unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a };
        MapObject object(name, x, y, width, height, color);
        if (row >> hasGeoCoordinates >> latitude >> longitude &&
            hasGeoCoordinates != 0)
            object.SetGeoCoordinates(latitude, longitude);

        if (name.rfind("Road ", 0) == 0) system.roads.push_back(object);
        else if (name.rfind("House ", 0) == 0) system.houses.push_back(object);
        else if (name.rfind("Bus Stop ", 0) == 0) system.busStops.push_back(object);
        else if (name == "School") system.school = object;
    }
}