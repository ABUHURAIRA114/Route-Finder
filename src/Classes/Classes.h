#pragma once
#include "raylib.h"
#include "Prototypes.h"
#include <vector>
#include <string>
using namespace std;

struct Button
{
    string text;
    float x, y, width, height;
    float paddingX, paddingY;
    Color backgroundColor;
    Color frontColor;

    Button(const string& text, float x, float y, float width, float height,
           float paddingX, float paddingY, Color backgroundColor, Color frontColor);

    bool IsClicked() const;
    bool IsHovered() const;
    void Draw() const;
};

struct BoxObject
{
    string name;
    float x, y, width, height;
    bool isSelected;
    Color color;

    BoxObject(string name, float x, float y, float width, float height, Color c);

    void Draw();
    bool IsHovered();
    bool IsClicked();
};

struct MapObject : BoxObject
{

    MapObject(string name, float x, float y, float width, float height, Color c);
    void Update();
};

struct System;

class SaveSystem
{
public:
    void SaveScene(System& system);
    void LoadScene(System& system);
};

struct System
{
    vector<MapObject> roads;
    vector<MapObject> houses;
    vector<MapObject> busStops;
    MapObject school{"School", 750.0f, 150.0f, 120.0f, 100.0f, BLUE};
    vector<Button> buttons;
    SaveSystem saveSystem;
    MapObject* selected = nullptr;
    void Start(), Update(), Draw(), MoveObject();
    void AddRoad(), AddHouse(), AddStop(), DeleteSelected(), SelectionHandle(), ButtonHandle();
};
