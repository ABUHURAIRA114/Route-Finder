#pragma once
#include "raylib.h"
#include "Prototypes.h"
#include <vector>
#include <string>
#include <cmath>
#include <unordered_set>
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
 
struct SaveSystem
{
    void SaveScene(System& system), LoadScene(System& system);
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

struct Grid
{
    Node** grid;
    Vector2 gridWorldSize;
    Vector2 worldBottomLeft;
    float nodeRadius , nodeDiameter;
    int gridsizeX, gridsizeY;
    Color color;

    Grid(float , Vector2 , System& );
    void Draw() , CreateGrid(System& ) ;
    vector<Node*> NodeNeighbors(Node* ) ;
    Node* NodeFromWorldPosition(Vector2) ;

};

struct Node
{
    int gCost , hCost ;
    int x, y;
    bool isWalkable;
    Color color;
    Vector2 worldPosition;
    Node* parent ;
    bool found ;

    Node() : gCost(0), hCost(0), x(0), y(0), isWalkable(true), color(GREEN), worldPosition({0, 0}), parent(nullptr), found(false) {}
    Node(bool val , int x , int y , Vector2 worldPosition);
    void Draw(float nodeRadius);

    int FCost() { return gCost + hCost; }



};

struct pathfinding
{
    Grid* grid;
    vector<Node*> open;
    unordered_set<Node*> closed;
    vector<Node*> path;

    pathfinding(Grid* grid) : grid(grid) {}

    void FindPath(Vector2 startPos, Vector2 targetPos);
    void RetracePath(Node* startNode, Node* endNode);
};
