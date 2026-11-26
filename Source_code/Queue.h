// ============================================================
// Queue.h  -  Member 2
// Queue implemented with a linked list (same idea as Lab 5,
// Example 4).  Stores the IDs of students waiting for a seat:
// first registered = first allocated  ->  FIFO.
// enqueue / dequeue / front / isEmpty / size are all O(1).
// ============================================================
#pragma once
#include "Models.h"

struct QueueNode {
    int data;          // student id
    QueueNode* next;
};

QueueNode* frontNode = NULL;
QueueNode* rearNode = NULL;
int queueCount = 0;

bool queueIsEmpty() { return frontNode == NULL; }
int queueSize() { return queueCount; }

// enqueue: add at the rear
void queueEnqueue(int value) {
    QueueNode* newnode = new QueueNode;
    newnode->data = value;
    newnode->next = NULL;
    if (rearNode == NULL) {            // queue was empty (single-element case)
        frontNode = rearNode = newnode;
    } else {
        rearNode->next = newnode;
        rearNode = newnode;
    }
    queueCount++;
}

// dequeue: remove from the front and return it through 'out'
bool queueDequeue(int& out) {
    if (queueIsEmpty()) return false;
    QueueNode* temp = frontNode;
    out = temp->data;
    frontNode = frontNode->next;
    if (frontNode == NULL) rearNode = NULL;   // queue became empty
    delete temp;
    queueCount--;
    return true;
}

// front (peek): read the first element without removing it
bool queueFront(int& out) {
    if (queueIsEmpty()) return false;
    out = frontNode->data;
    return true;
}

// Remove a given id from anywhere in the queue (when a waiting student is deleted). O(n)
bool queueRemove(int value) {
    QueueNode* prev = NULL;
    QueueNode* cur = frontNode;
    while (cur != NULL && cur->data != value) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return false;
    if (prev == NULL) frontNode = cur->next;
    else prev->next = cur->next;
    if (cur == rearNode) rearNode = prev;
    delete cur;
    queueCount--;
    return true;
}

// index 0 = front.  Used only to display the queue.  O(n)
bool queueGetAt(int index, int& out) {
    if (index < 0 || index >= queueCount) return false;
    QueueNode* p = frontNode;
    for (int i = 0; i < index; i++) p = p->next;
    out = p->data;
    return true;
}
