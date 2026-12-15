#include "../Classes/Classes.h"

HeapNode* Heap::NodeAtIndex(int index) const
{
    if (index < 0 || root == nullptr) return nullptr;

    int pathIndex = index + 1;
    int level = 1;
    while (level <= pathIndex / 2)
        level *= 2;

    HeapNode* current = root;
    for (level /= 2; level > 0 && current != nullptr; level /= 2)
        current = (pathIndex / level) % 2 == 0 ? current->left : current->right;

    return current;
}

bool Heap::HasHigherPriority(const GridNode* left, const GridNode* right) const
{
    if (left->FCost() != right->FCost())
        return left->FCost() < right->FCost();
    return left->hCost < right->hCost;
}

void Heap::SwapValues(HeapNode* left, HeapNode* right)
{
    std::swap(left->value, right->value);
    left->value->heapEntry = left;
    right->value->heapEntry = right;
}

void Heap::SortUp(HeapNode* entry)
{
    while (entry->parent != nullptr && HasHigherPriority(entry->value, entry->parent->value))
    {
        HeapNode* parent = entry->parent;
        SwapValues(entry, parent);
        entry = parent;
    }
}

void Heap::SortDown(HeapNode* entry)
{
    while (entry != nullptr)
    {
        HeapNode* bestChild = nullptr;
        if (entry->left != nullptr)
            bestChild = entry->left;

        if (entry->right != nullptr &&
            (bestChild == nullptr ||
             HasHigherPriority(entry->right->value, bestChild->value)))
            bestChild = entry->right;

        if (bestChild == nullptr ||
            !HasHigherPriority(bestChild->value, entry->value))
            return;

        SwapValues(entry, bestChild);
        entry = bestChild;
    }
}

void Heap::Add(GridNode* value)
{
    if (value == nullptr || value->heapEntry != nullptr) return;

    HeapNode* parent = count == 0 ? nullptr : NodeAtIndex((count - 1) / 2);
    HeapNode* entry = new HeapNode(value, parent);

    if (parent == nullptr) root = entry;
    else if (count % 2 == 1) parent->left = entry;
    else parent->right = entry;

    value->heapEntry = entry;
    count++;
    SortUp(entry);
}

GridNode* Heap::RemoveFirst()
{
    if (root == nullptr) return nullptr;

    GridNode* first = root->value;
    if (count == 1)
    {
        delete root;
        root = nullptr;
        count = 0;
        first->heapEntry = nullptr;
        return first;
    }

    HeapNode* last = NodeAtIndex(count - 1);
    root->value = last->value;
    root->value->heapEntry = root;

    if (last->parent->left == last)
        last->parent->left = nullptr;
    else
        last->parent->right = nullptr;
    delete last;

    count--;
    first->heapEntry = nullptr;
    SortDown(root);
    return first;
}

void Heap::UpdateItem(GridNode* value)
{
    if (!Contains(value)) return;
    HeapNode* entry = value->heapEntry;
    SortUp(entry);
    SortDown(entry);
}

bool Heap::Contains(const GridNode* value) const
{
    return value != nullptr &&
           value->heapEntry != nullptr &&
           value->heapEntry->value == value;
}

void Heap::DestroySubtree(HeapNode* entry)
{
    if (entry == nullptr) return;

    DestroySubtree(entry->left);
    DestroySubtree(entry->right);

    if (entry->value->heapEntry == entry)
        entry->value->heapEntry = nullptr;

    delete entry;
}

void Heap::Clear()
{
    DestroySubtree(root);
    root = nullptr;
    count = 0;
}
