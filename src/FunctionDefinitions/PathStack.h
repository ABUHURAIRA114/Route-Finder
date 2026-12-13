#include "../Classes/Classes.h"

void PathStack::Push(Node* val)
{
    head = new PathNode(val, head);
    count++;
}

Node* PathStack::Pop()
{
    if (head==NULL) return NULL; 
    
    Node* n = head->node;
    PathNode* p = head;
    head = head->next;

    delete p;
    p = NULL;
    count--;

    return n;
}

void PathStack::Clear()
{
    while (head!=NULL)
    {
        PathNode* n = head->next;
        delete head;
        head = NULL;
        head = n;
    }
    count = 0;
}