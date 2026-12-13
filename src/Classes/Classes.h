#pragma once
#include "raylib.h"
#include "Prototypes.h"
#include <vector>
#include <string>
#include <cmath>
#include <unordered_set>
#include <limits>
#include <utility>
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
    MapObject(string, float, float, float, float, Color);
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
    PathStack(const PathStack&) = delete;
    PathStack& operator=(const PathStack&) = delete;
    PathStack(PathStack&& other) noexcept : head(other.head), count(other.count)
    {
        other.head = nullptr;
        other.count = 0;
    }
    PathStack& operator=(PathStack&& other) noexcept
    {
        if (this != &other)
        {
            Clear();
            head = other.head;
            count = other.count;
            other.head = nullptr;
            other.count = 0;
        }
        return *this;
    }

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
    vector<PathStack> routes;
    MapObject school{"School", 750.0f, 150.0f, 120.0f, 100.0f, BLUE};
    vector<Button> buttons;
    SaveSystem saveSystem;
    MapObject* selected = nullptr;
    Grid* grid = nullptr;
    bool routesDirty = true;
    ~System();
    void Start(), Update(), Draw(), MoveObject(), FindRoutes(), SortRoutes();
    void QuickSortRoutes(int low, int high);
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
    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;

    bool IsEmpty() const { return root == nullptr; }
    void Add(Node*);
    Node* RemoveFirst();
    void UpdateItem(Node*);
    bool Contains(const Node*) const;
    void Clear();

private:
    HeapNode* NodeAtIndex(int) const;
    bool HasHigherPriority(const Node*, const Node*) const;
    void SwapValues(HeapNode*, HeapNode*);
    void SortUp(HeapNode*);
    void SortDown(HeapNode*);
    void DestroySubtree(HeapNode*);
};

struct PathFinding
{
    Grid* grid;
    PathStack path;

    PathFinding(Grid* grid) : grid(grid) {}

    void FindPath(Vector2, Vector2);
    void RetracePath(Node*, Node*);
};
