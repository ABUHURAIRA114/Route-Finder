#pragma once

#include "raylib.h"
#include "raymath.h"
#include "Prototypes.h"
#include <vector>
#include <string>
#include <cmath>
#include <unordered_set> 
using namespace std;

struct BoxObject
{
    string name;
    float x, y, width, height;
    bool isSelected;
    Color color;

    BoxObject(string, float, float, float, float, Color);

    void Draw(); 
    bool IsHovered(), IsClicked();
};

struct Button : BoxObject
{
    string text;

    Button(const string&, float, float, float, float, Color);
    void Draw();  
};

struct MapObject : BoxObject
{
    MapObject(string, float, float, float, float, Color); 
};
 
struct SaveSystem
{
    void SaveScene(System&), LoadScene(System&);
};

struct PathList
{
    PathNode* head;
    int count;

    PathList() : head(nullptr), count(0) {}
    ~PathList() { Clear(); }

    void Push(MapObject*), Clear();
};

struct PathNode
{
    MapObject* mapObject;
    PathNode* next;

    PathNode(MapObject* mapObject, PathNode* next = nullptr) : mapObject(mapObject), next(next) {}
};

struct UndoNode
{
    int action;
    int objectType;
    int index;
    MapObject object;
    UndoNode* next;

    UndoNode(int action, int objectType, int index, const MapObject& object, UndoNode* next = nullptr)
        : action(action), objectType(objectType), index(index), object(object), next(next) {}
};

struct UndoStack
{
    UndoNode* top;
    int count;

    UndoStack() : top(nullptr), count(0) {}
    ~UndoStack();
    
    bool IsEmpty() const { return top == nullptr; }
    void Push(int, int, int, const MapObject&), Pop(), Clear();
};

struct PathQueue
{
    Vector2* path;
    int front, rear, totalSize;

    PathQueue() : path(nullptr), front(-1), rear(-1), totalSize(0) {}

    void Enqueue(Vector2&);
    Vector2 Dequeue();
    bool IsEmpty() const { return front == -1; }
    void Clear();
    bool IsFull() const
    {
        return totalSize > 0 && (rear + 1) % totalSize == front;
    }
};

struct Stack
{
    Vector2* items;
    int topIndex;
    int capacity;

    Stack() : items(nullptr), topIndex(-1), capacity(0) {}
    ~Stack();

    bool IsEmpty() const { return topIndex < 0; }
    void Push(Vector2&);
    Vector2 Pop();
    Vector2 Peek() const;
    void Clear();
};

struct Bus
{
    Vector2 initPos, position, dimensions, currTarget;
    PathQueue path;
    float speed, rotation;
    Stack busStopTargets;
    float stopTimer, stopDuration;
    bool isStopped, approachingBusStop;

    Bus() : initPos({0.0f, 0.0f}), position({0.0f, 0.0f}),
        dimensions({60.0f, 30.0f}), currTarget({0.0f, 0.0f}),
        speed(180.0f), rotation(0.0f), stopTimer(0.0f),
        stopDuration(2.0f), isStopped(false), approachingBusStop(false) {}

    Bus(Vector2 startPosition, Vector2 dim, float sp)
        : position(startPosition), initPos(startPosition),
          dimensions(dim), currTarget(startPosition), speed(sp), rotation(0.0f),
          stopTimer(0.0f), stopDuration(2.0f), isStopped(false),
          approachingBusStop(false) {}

    void Start(), Update(float), Draw(), NextTarget();
};

struct System
{
    UndoStack undoStack;
    bool wasChanging = false;
    void Undo();
    bool FindObject(MapObject*, int&, int&);
    
    vector<MapObject>* ListOfType(int);
    vector<MapObject> roads;
    vector<MapObject> houses;
    vector<MapObject> busStops;
    PathList pathList;
    vector<Vector2> followedPath;
    vector<pair<string, int>> busStopHouseCounts;

    vector<vector<Vector2>> housePaths;
    vector<int> houseStopIndex;
    int** distanceMatrix = nullptr;
    int distanceMatrixSize = 0;
    MapObject school{"School", 750.0f, 150.0f, 120.0f, 100.0f, BLUE};
    Bus bus;
    bool sendingBus = false;
    bool routesFound = false;
    vector<Button> buttons;
    SaveSystem saveSystem;
    MapObject* selected = nullptr;
    Grid* grid = nullptr;
    float oldX, oldY, oldWidth, oldHeight;
    bool showUI = true;
    bool showGraph = true;
    ~System();
    void Start(), Update(), Draw(), MoveObject(), FindRoutes(), FollowPath(), ClearDistanceMatrix();
    void AddRoad(), AddHouse(), AddStop(), DeleteSelected(), SelectionHandle(), ButtonHandle();
    void AssignHouses(), ClearHouseAssignments();
    void QuickSortBusStopHouseCounts(int, int);
};  

struct Grid
{
    GridNode** grid;
    Vector2 gridWorldSize;
    Vector2 worldBottomLeft;
    float nodeRadius , nodeDiameter;
    int gridsizeX, gridsizeY;
    Color color;

    Grid(float , Vector2 , System& );
    ~Grid();
    void Draw() , CreateGrid(System& ) ;
    vector<GridNode*> GridNodeNeighbors(GridNode*);
    GridNode* GridNodeFromWorldPosition(Vector2);
    GridNode* ClosestWalkableGridNode(Vector2);
};

struct GridNode
{
    int gCost, hCost;
    int x, y;
    bool isWalkable;
    Color color;
    Vector2 worldPosition;
    GridNode* parent;
    HeapNode* heapEntry;
    bool found;

    GridNode() : gCost(0), hCost(0), x(0), y(0), isWalkable(true), color(GREEN), worldPosition({0, 0}), parent(nullptr), heapEntry(nullptr), found(false) {}
    GridNode(bool, int, int, Vector2);
    void Draw(float);

    int FCost() const { return gCost + hCost; }
};

struct HeapNode
{
    GridNode* value;
    HeapNode* parent;
    HeapNode* left;
    HeapNode* right;

    HeapNode(GridNode* value, HeapNode* parent = nullptr)
        : value(value), parent(parent), left(nullptr), right(nullptr) {}
};

class Heap
{
public:
    HeapNode* root;
    int count;

    Heap() : root(nullptr), count(0) {}
    ~Heap() { Clear(); }

    bool Contains(const GridNode*) const, HasHigherPriority(const GridNode*, const GridNode*) const;
    bool IsEmpty() const { return root == nullptr; }

    GridNode* RemoveFirst();
    HeapNode* NodeAtIndex(int) const;

    void Add(GridNode*), UpdateItem(GridNode*),
    SwapValues(HeapNode*, HeapNode*), SortUp(HeapNode*), SortDown(HeapNode*),
    Clear(), DestroySubtree(HeapNode*);
};

class PathFinding
{
public:
    Grid* grid;

    PathFinding(Grid* grid) : grid(grid) {}

    int FindPath(Vector2, Vector2);
};
