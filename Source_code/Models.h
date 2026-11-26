// ============================================================
// Models.h  -  Shared data model (owner: Member 6)
// Every other file includes this one.
// ============================================================
#pragma once
#include <iostream>
#include <string>
using namespace std;

// ---------- Student record (stored in the BST, key = id) ----------
struct Student {
    int id;
    string name;
    int hallId;   // -1 = no hall yet (waiting)
    int seat;     // -1 = no seat yet
};

Student makeStudent(int id, string name) {
    Student s;
    s.id = id;
    s.name = name;
    s.hallId = -1;
    s.seat = -1;
    return s;
}

void printStudent(const Student& s) {
    cout << "  ID: " << s.id << " | Name: " << s.name << " | ";
    if (s.hallId == -1) cout << "Status: Waiting (no seat)";
    else cout << "Hall " << s.hallId << ", Seat " << s.seat;
    cout << endl;
}

// ---------- Action record (stored in the Stack, used for Undo) ----------
enum ActionType { ACT_ASSIGN, ACT_MOVE };

struct Action {
    ActionType type;
    int studentId;
    int oldHall, oldSeat;   // -1 for ASSIGN
    int newHall, newSeat;
};

// ---------- Exam hall record (stored in the Linked List) ----------
struct Hall {
    int id;
    string name;
    int capacity;
    int occupied;
    int* seats;   // seats[k] = id of the student in seat k+1, 0 = empty seat
};

Hall makeHall(int id, string name, int capacity) {
    Hall h;
    h.id = id;
    h.name = name;
    h.capacity = capacity;
    h.occupied = 0;
    h.seats = new int[capacity];
    for (int k = 0; k < capacity; k++) h.seats[k] = 0;
    return h;
}

int hallFreeSeats(const Hall& h) { return h.capacity - h.occupied; }

// first empty seat number (1-based), or -1 if the hall is full.  O(capacity)
int hallFirstFreeSeat(const Hall& h) {
    for (int k = 0; k < h.capacity; k++)
        if (h.seats[k] == 0) return k + 1;
    return -1;
}

bool hallOccupy(Hall& h, int seat, int studentId) {
    if (seat < 1 || seat > h.capacity || h.seats[seat - 1] != 0) return false;
    h.seats[seat - 1] = studentId;
    h.occupied++;
    return true;
}

bool hallRelease(Hall& h, int seat) {
    if (seat < 1 || seat > h.capacity || h.seats[seat - 1] == 0) return false;
    h.seats[seat - 1] = 0;
    h.occupied--;
    return true;
}
