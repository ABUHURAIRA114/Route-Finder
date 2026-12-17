struct UndoNode;
struct UndoStack;
struct System;
struct BoxObject;
struct MapObject;
struct Button;
struct SaveSystem;
struct Grid;
struct GridNode;
class PathFinding;
struct PathList;
struct PathNode;
class Heap;
struct HeapNode;
struct Bus ;
struct PathQueue;
struct Stack;

const int DESELECT_OBJECT_KEY = KEY_ESCAPE;
const int MOUSE_SELECTION = 0;
const int MOVE_UP_KEY = KEY_W;
const int MOVE_LEFT_KEY = KEY_A;
const int MOVE_DOWN_KEY = KEY_S;
const int MOVE_RIGHT_KEY = KEY_D;
const int SCALE_HEIGHT_UP_KEY = KEY_UP;
const int SCALE_HEIGHT_DOWN_KEY = KEY_DOWN;
const int SCALE_WIDTH_UP_KEY = KEY_RIGHT;
const int SCALE_WIDTH_DOWN_KEY = KEY_LEFT;

const int UNDO_KEY = KEY_Z;

const int UNDO_ADD = 0;
const int UNDO_DELETE = 1;
const int UNDO_CHANGE = 2;

const int OBJ_ROAD = 0;
const int OBJ_HOUSE = 1;
const int OBJ_STOP = 2;
const int OBJ_SCHOOL = 3;