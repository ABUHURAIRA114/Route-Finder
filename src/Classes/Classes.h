#pragma once
#include "raylib.h"
#include "Prototypes.h"
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <unordered_set>
#include <limits>
#include <utility>
#include <stack>
#include <stdexcept>
#include "RouteSolver.h"
using namespace std;

struct Button
{
    string text;
    float x, y, width, height;
    float paddingX, paddingY;
    Color backgroundColor;
    Color frontColor;

    Button(const string&, float, float, float, float, float, float, Color, Color);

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

    BoxObject(string, float, float, float, float, Color);

    void Draw();
    bool IsHovered();
    bool IsClicked();
};

struct MapObject : BoxObject
{
    double latitude;
    double longitude;
    bool hasGeoCoordinates;
    double routeTotalCost;
    double routeLegCost;
    size_t routeSequence;

    MapObject(string, float, float, float, float, Color);
    void SetGeoCoordinates(double, double);
    void Update();
};
 
struct SaveSystem
{
    void SaveScene(System&), LoadScene(System&);
};

struct PathStack
{
    PathNode* head;
    int count;

    PathStack() : head(nullptr), count(0) {}
    ~PathStack() { Clear(); }

    void Push(Node*), Clear();
    Node* Pop();
};

struct PathNode
{
    Node* node;
    PathNode* next;

    PathNode(Node* node, PathNode* next = nullptr) : node(node), next(next) {}
};

struct System
{
    vector<MapObject> roads;
    vector<MapObject> houses;
    vector<MapObject> busStops;
    int** distanceMatrix = nullptr;
    int distanceMatrixSize = 0;
    RouteCostMatrix routeCostMatrix;
    RouteCostFunction routeCostFunction;
    MapObject school{"School", 750.0f, 150.0f, 120.0f, 100.0f, BLUE};
    stack<MapObject> routeStack;
    RouteResult bestRoute;
    RouteSolveOptions routeOptions;
    size_t routeStartIndex = 0;
    string routeError;
    vector<Button> buttons;
    SaveSystem saveSystem;
    MapObject* selected = nullptr;
    Grid* grid = nullptr;
    bool showUI = true;
    ~System();
    void Start(), Update(), Draw(), MoveObject(), FindRoutes(), ClearDistanceMatrix();
    void ClearRouteStack(), RebuildRouteStack(const vector<MapObject>&, const RouteResult&);
    void SetRouteCostFunction(const RouteCostFunction&);
    void SetStopCoordinates(MapObject&, const RouteCoordinate&);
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
    ~Grid();
    void Draw() , CreateGrid(System& ) ;
    vector<Node*> NodeNeighbors(Node* ) ;
    Node* NodeFromWorldPosition(Vector2) ;
    Node* ClosestWalkableNode(Vector2);
};

struct Node
{
    int gCost, hCost;
    int x, y;
    bool isWalkable;
    Color color;
    Vector2 worldPosition;
    Node* parent;
    HeapNode* heapEntry;
    bool found;

    Node() : gCost(0), hCost(0), x(0), y(0), isWalkable(true), color(GREEN), worldPosition({0, 0}), parent(nullptr), heapEntry(nullptr), found(false) {}
    Node(bool, int, int, Vector2);
    void Draw(float);

    int FCost() const { return gCost + hCost; }
};

struct HeapNode
{
    Node* value;
    HeapNode* parent;
    HeapNode* left;
    HeapNode* right;

    HeapNode(Node* value, HeapNode* parent = nullptr)
        : value(value), parent(parent), left(nullptr), right(nullptr) {}
};

struct Heap
{
    HeapNode* root;
    int count;

    Heap() : root(nullptr), count(0) {}
    ~Heap() { Clear(); }

    bool Contains(const Node*) const, HasHigherPriority(const Node*, const Node*) const;
    bool IsEmpty() const { return root == nullptr; }

    Node* RemoveFirst();
    HeapNode* NodeAtIndex(int) const;

    void Add(Node*), UpdateItem(Node*),
    SwapValues(HeapNode*, HeapNode*), SortUp(HeapNode*), SortDown(HeapNode*),
    Clear(), DestroySubtree(HeapNode*);
};

struct PathFinding
{
    Grid* grid;
    PathStack path;

    PathFinding(Grid* grid) : grid(grid) {}

    int FindPath(Vector2, Vector2);
    void RetracePath(Node*, Node*);
};
