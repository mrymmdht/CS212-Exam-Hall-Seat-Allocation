// ============================================================
// LinkedList.h  -  Member 3
// Singly linked list of exam hall records (Lecture 5 / Lab 5).
// Insert (with duplicate check) O(n), Search O(n),
// Delete O(n), Traversal/Display O(n).
// ============================================================
#pragma once
#include <iomanip>
#include "Models.h"

struct HallNode {
    Hall data;
    HallNode* next;
};

HallNode* hallHead = NULL;   // first node of the list
int hallCount = 0;

bool hallIsEmpty() { return hallHead == NULL; }
int hallSize() { return hallCount; }

// Search: find a hall by id, returns pointer to the stored record or NULL
Hall* hallFind(int id) {
    HallNode* p = hallHead;
    while (p != NULL) {
        if (p->data.id == id) return &p->data;
        p = p->next;
    }
    return NULL;
}

// Insert at the end of the list.  Duplicate ids are rejected.
bool hallInsert(int id, string name, int capacity) {
    if (hallFind(id) != NULL) return false;
    HallNode* newnode = new HallNode;
    newnode->data = makeHall(id, name, capacity);
    newnode->next = NULL;
    if (hallHead == NULL) {
        hallHead = newnode;
    } else {
        HallNode* p = hallHead;
        while (p->next != NULL) p = p->next;
        p->next = newnode;
    }
    hallCount++;
    return true;
}

// Delete by id.  Handles first / middle / last / only node.
bool hallDelete(int id) {
    HallNode* prev = NULL;
    HallNode* cur = hallHead;
    while (cur != NULL && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return false;
    if (prev == NULL) hallHead = cur->next;
    else prev->next = cur->next;
    delete[] cur->data.seats;
    delete cur;
    hallCount--;
    return true;
}

// i-th hall (0-based).  Used to copy the halls into an array for sorting.
Hall* hallGetAt(int index) {
    if (index < 0 || index >= hallCount) return NULL;
    HallNode* p = hallHead;
    for (int i = 0; i < index; i++) p = p->next;
    return &p->data;
}

void hallPrintHeader() {
    cout << "  " << left << setw(8) << "HallID" << setw(18) << "Name"
         << setw(10) << "Capacity" << setw(10) << "Occupied" << "Free" << endl;
}

void hallPrintRow(const Hall& h) {
    cout << "  " << left << setw(8) << h.id << setw(18) << h.name
         << setw(10) << h.capacity << setw(10) << h.occupied
         << hallFreeSeats(h) << endl;
}

// Traversal: print every hall from head to tail
void hallDisplay() {
    if (hallIsEmpty()) {
        cout << "  No halls registered yet." << endl;
        return;
    }
    hallPrintHeader();
    HallNode* p = hallHead;
    while (p != NULL) {
        hallPrintRow(p->data);
        p = p->next;
    }
}
