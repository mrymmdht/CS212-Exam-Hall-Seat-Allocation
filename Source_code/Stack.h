// ============================================================
// Stack.h  -  Member 1
// Stack implemented with a linked list (same idea as Lab 5,
// Example 3).  Stores the recent seat changes (Action) so the
// LAST change can be undone FIRST  ->  LIFO.
// push / pop / top / isEmpty / size are all O(1).
// ============================================================
#pragma once
#include "Models.h"

struct StackNode {
    Action data;
    StackNode* next;
};

StackNode* topNode = NULL;   // the top of the stack
int stackCount = 0;

bool stackIsEmpty() { return topNode == NULL; }
int stackSize() { return stackCount; }

// push: add an action on top of the stack
void stackPush(Action a) {
    StackNode* newnode = new StackNode;
    newnode->data = a;
    newnode->next = topNode;
    topNode = newnode;
    stackCount++;
}

// pop: remove the top action and return it through 'out'
bool stackPop(Action& out) {
    if (stackIsEmpty()) return false;       // empty stack -> safe failure
    StackNode* temp = topNode;
    out = temp->data;
    topNode = temp->next;
    delete temp;
    stackCount--;
    return true;
}

// top (peek): read the top action without removing it
bool stackTop(Action& out) {
    if (stackIsEmpty()) return false;
    out = topNode->data;
    return true;
}

// index 0 = top (most recent).  Used only to display the history.  O(n)
bool stackGetAt(int index, Action& out) {
    if (index < 0 || index >= stackCount) return false;
    StackNode* p = topNode;
    for (int i = 0; i < index; i++) p = p->next;
    out = p->data;
    return true;
}
