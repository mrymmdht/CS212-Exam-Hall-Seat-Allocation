// ============================================================
// SeatSystem.h  -  Member 6 (Integration)
// Connects the four data structures:
//   BST        -> every registered student (lookup by ID)
//   Queue      -> students waiting for a seat (FIFO)
//   Linked list-> exam halls and their seats
//   Stack      -> history of seat changes (Undo, LIFO)
// Every operation keeps all four consistent.
// ============================================================
#pragma once
#include "Models.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "BST.h"
#include "Algorithms.h"

// ---------------- Halls ----------------
bool addHall(int id, string name, int capacity) {
    if (hallFind(id) != NULL) {
        cout << "  [!] A hall with ID " << id << " already exists." << endl;
        return false;
    }
    hallInsert(id, name, capacity);
    cout << "  Hall " << id << " (" << name << ") added with " << capacity << " seats." << endl;
    return true;
}

bool removeHall(int id) {
    Hall* h = hallFind(id);
    if (h == NULL) { cout << "  [!] Hall " << id << " not found." << endl; return false; }
    if (h->occupied > 0) {
        cout << "  [!] Cannot remove: hall still has " << h->occupied << " student(s)." << endl;
        return false;
    }
    hallDelete(id);
    cout << "  Hall " << id << " removed." << endl;
    return true;
}

void showHallSeatMap(int id) {
    Hall* h = hallFind(id);
    if (h == NULL) { cout << "  [!] Hall " << id << " not found." << endl; return; }
    cout << "  Hall " << h->id << " - " << h->name << " (" << h->occupied << "/" << h->capacity << ")" << endl;
    for (int k = 0; k < h->capacity; k++) {
        cout << "   Seat " << (k + 1) << ": ";
        if (h->seats[k] == 0) cout << "-- empty --";
        else {
            Student* s = bstSearch(h->seats[k]);
            cout << h->seats[k] << (s != NULL ? "  " + s->name : "");
        }
        cout << endl;
    }
}

// Algorithm demo: halls sorted by free seats (Insertion Sort)
void showHallsSorted(bool byFree) {
    if (hallIsEmpty()) { cout << "  No halls registered yet." << endl; return; }
    int n = hallSize();
    Hall** arr = new Hall*[n];
    for (int i = 0; i < n; i++) arr[i] = hallGetAt(i);
    insertionSortHalls(arr, n, byFree);
    cout << (byFree ? "  Halls sorted by FREE seats (most first):" : "  Halls sorted by ID:") << endl;
    hallPrintHeader();
    for (int i = 0; i < n; i++) hallPrintRow(*arr[i]);
    delete[] arr;
}

// ---------------- Students ----------------
// BST (store record) + Queue (wait for a seat)
bool registerStudent(int id, string name) {
    if (!bstInsert(makeStudent(id, name))) {
        cout << "  [!] Student ID " << id << " already exists." << endl;
        return false;
    }
    queueEnqueue(id);
    cout << "  Student " << id << " (" << name << ") registered. Queue position: " << queueSize() << endl;
    return true;
}

bool updateStudentName(int id, string newName) {
    Student* s = bstSearch(id);
    if (s == NULL) { cout << "  [!] Student " << id << " not found." << endl; return false; }
    s->name = newName;
    cout << "  Name updated." << endl;
    return true;
}

void searchStudent(int id) {
    Student* s = bstSearch(id);
    if (s == NULL) cout << "  [!] Student " << id << " not found." << endl;
    else printStudent(*s);
}

void showWaitingQueue() {
    if (queueIsEmpty()) { cout << "  Waiting queue is empty." << endl; return; }
    cout << "  Waiting queue (front -> rear):" << endl;
    for (int i = 0; i < queueSize(); i++) {
        int id;
        queueGetAt(i, id);
        Student* s = bstSearch(id);
        cout << "   " << (i + 1) << ". " << id << (s != NULL ? "  " + s->name : "") << endl;
    }
}

// ---------------- Scenario 1: allocate next waiting student ----------------
// Queue -> BST -> Linked list (+ sort) -> Stack
bool allocateNext() {
    if (queueIsEmpty()) { cout << "  [!] Nobody is waiting." << endl; return false; }
    if (hallIsEmpty()) { cout << "  [!] No halls exist. Add a hall first." << endl; return false; }

    // choose the hall with the most free seats (Insertion Sort)
    int n = hallSize();
    Hall** arr = new Hall*[n];
    for (int i = 0; i < n; i++) arr[i] = hallGetAt(i);
    insertionSortHalls(arr, n, true);
    Hall* best = arr[0];
    delete[] arr;

    if (hallFreeSeats(*best) == 0) {                  // full-capacity condition
        cout << "  [!] All halls are full. Student stays in the queue." << endl;
        return false;
    }

    int id;
    queueDequeue(id);
    Student* s = bstSearch(id);
    if (s == NULL) { cout << "  [!] Internal error: student not in BST." << endl; return false; }

    int seat = hallFirstFreeSeat(*best);
    hallOccupy(*best, seat, id);
    s->hallId = best->id;
    s->seat = seat;

    Action a;
    a.type = ACT_ASSIGN;
    a.studentId = id;
    a.oldHall = a.oldSeat = -1;
    a.newHall = best->id;
    a.newSeat = seat;
    stackPush(a);

    cout << "  Student " << id << " (" << s->name << ") -> Hall " << best->id << ", Seat " << seat << endl;
    return true;
}

// ---------------- Scenario 2: move an allocated student ----------------
bool moveStudent(int id, int newHallId) {
    Student* s = bstSearch(id);
    if (s == NULL) { cout << "  [!] Student " << id << " not found." << endl; return false; }
    if (s->hallId == -1) { cout << "  [!] Student has no seat yet, nothing to move." << endl; return false; }
    Hall* nh = hallFind(newHallId);
    if (nh == NULL) { cout << "  [!] Hall " << newHallId << " not found." << endl; return false; }
    if (nh->id == s->hallId) { cout << "  [!] Student is already in this hall." << endl; return false; }
    if (hallFreeSeats(*nh) == 0) { cout << "  [!] Target hall is full." << endl; return false; }

    Hall* oh = hallFind(s->hallId);
    int newSeat = hallFirstFreeSeat(*nh);

    Action a;
    a.type = ACT_MOVE;
    a.studentId = id;
    a.oldHall = s->hallId;
    a.oldSeat = s->seat;
    a.newHall = nh->id;
    a.newSeat = newSeat;

    hallRelease(*oh, s->seat);
    hallOccupy(*nh, newSeat, id);
    s->hallId = nh->id;
    s->seat = newSeat;
    stackPush(a);

    cout << "  Student " << id << " moved to Hall " << nh->id << ", Seat " << newSeat << endl;
    return true;
}

// ---------------- Scenario 3: undo the last seat change ----------------
bool undoLast() {
    Action a;
    if (!stackPop(a)) { cout << "  [!] Nothing to undo (history is empty)." << endl; return false; }

    Student* s = bstSearch(a.studentId);
    Hall* nh = hallFind(a.newHall);
    // stale action: student was deleted / changed after this action
    if (s == NULL || nh == NULL || s->hallId != a.newHall || s->seat != a.newSeat) {
        cout << "  [!] That action is outdated (student changed or deleted). Skipped." << endl;
        return false;
    }

    if (a.type == ACT_ASSIGN) {
        hallRelease(*nh, a.newSeat);
        s->hallId = -1;
        s->seat = -1;
        queueEnqueue(s->id);                       // back to the waiting queue (at the rear)
        cout << "  Undo ASSIGN: student " << s->id << " returned to the waiting queue." << endl;
    } else {
        Hall* oh = hallFind(a.oldHall);
        if (oh == NULL || oh->seats[a.oldSeat - 1] != 0) {   // old seat taken meanwhile
            stackPush(a);                                    // keep the action, nothing changed
            cout << "  [!] Cannot undo: the old seat is no longer free." << endl;
            return false;
        }
        hallRelease(*nh, a.newSeat);
        hallOccupy(*oh, a.oldSeat, s->id);
        s->hallId = a.oldHall;
        s->seat = a.oldSeat;
        cout << "  Undo MOVE: student " << s->id << " back to Hall " << a.oldHall << ", Seat " << a.oldSeat << endl;
    }
    return true;
}

void showHistory() {
    if (stackIsEmpty()) { cout << "  History is empty." << endl; return; }
    cout << "  Recent seat changes (newest first):" << endl;
    for (int i = 0; i < stackSize(); i++) {
        Action a;
        stackGetAt(i, a);
        cout << "   " << (i + 1) << ". ";
        if (a.type == ACT_ASSIGN)
            cout << "ASSIGN student " << a.studentId << " -> Hall " << a.newHall << " Seat " << a.newSeat;
        else
            cout << "MOVE student " << a.studentId << " : Hall " << a.oldHall << " Seat " << a.oldSeat
                 << " -> Hall " << a.newHall << " Seat " << a.newSeat;
        cout << endl;
    }
}

// ---------------- Delete a student (BST + Queue + Linked list) ----------------
bool deleteStudent(int id) {
    Student* s = bstSearch(id);
    if (s == NULL) { cout << "  [!] Student " << id << " not found." << endl; return false; }
    if (s->hallId != -1) {
        Hall* h = hallFind(s->hallId);
        if (h != NULL) hallRelease(*h, s->seat);
    } else {
        queueRemove(id);
    }
    bstDelete(id);
    cout << "  Student " << id << " deleted." << endl;
    return true;
}

// ---------------- Students list (traversals) ----------------
void listStudents(int order) {
    if (order == 1) { cout << "  Inorder (sorted by ID):" << endl; bstInorder(); }
    else if (order == 2) { cout << "  Preorder:" << endl; bstPreorder(); }
    else { cout << "  Postorder:" << endl; bstPostorder(); }
}

void showStats() {
    int allocated = 0;
    for (int i = 0; i < hallSize(); i++) allocated += hallGetAt(i)->occupied;
    cout << "  Halls: " << hallSize()
         << " | Students: " << bstSize() << " (tree height " << bstHeight() << ")"
         << " | Allocated: " << allocated
         << " | Waiting: " << queueSize()
         << " | History: " << stackSize() << endl;
}

// ---------------- Demo data (for screenshots / testing) ----------------
void loadDemo() {
    addHall(101, "Hall A", 3);
    addHall(102, "Hall B", 2);
    registerStudent(1005, "Ahmed");
    registerStudent(1002, "Sara");
    registerStudent(1008, "Omar");
    registerStudent(1001, "Mona");
    registerStudent(1010, "Youssef");
}
