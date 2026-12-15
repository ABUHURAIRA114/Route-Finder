#pragma once

#include "../Classes/Classes.h"
#include <fstream>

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
                 << (int)o.color.b << ' ' << (int)o.color.a << '\n';
        }
    };

    const MapObject& school = system.school;
    file << '"' << school.name << "\" "
         << school.x << ' ' << school.y << ' ' << school.width << ' ' << school.height << ' '
         << (int)school.color.r << ' ' << (int)school.color.g << ' '
         << (int)school.color.b << ' ' << (int)school.color.a << '\n';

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

    string name;
    float x, y, width, height;
    int r, g, b, a;

    while (file.ignore() && std::getline(file, name, '"') &&
           file >> x >> y >> width >> height >> r >> g >> b >> a)
    {
        file.ignore();

        Color color = { (unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a };

        if (name.rfind("Road ", 0) == 0) system.roads.emplace_back(name, x, y, width, height, color);
        else if (name.rfind("House ", 0) == 0) system.houses.emplace_back(name, x, y, width, height, color);
        else if (name.rfind("Bus Stop ", 0) == 0) system.busStops.emplace_back(name, x, y, width, height, color);
        else if (name == "School") system.school = MapObject(name, x, y, width, height, color);
    }
}