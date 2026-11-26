// ============================================================
// main.cpp  -  Member 6
// Exam Hall Seat Allocation System  (CS212 course project)
// Menu-driven console application.
// ============================================================
#include <iostream>
#include "Validation.h"
#include "SeatSystem.h"
using namespace std;

void printMenu() {
    cout << "\n=========== Exam Hall Seat Allocation ===========\n"
         << " HALLS\n"
         << "  1. Add hall            2. Remove hall\n"
         << "  3. Show halls          4. Show hall seat map\n"
         << "  5. Sort halls (Insertion Sort)\n"
         << " STUDENTS\n"
         << "  6. Register student    7. Show waiting queue\n"
         << "  8. Search student      9. Update student name\n"
         << " 10. Delete student     11. List students (BST traversal)\n"
         << " ALLOCATION\n"
         << " 12. Allocate next waiting student\n"
         << " 13. Move student to another hall\n"
         << " 14. Undo last seat change\n"
         << " 15. Show history (stack)\n"
         << " OTHER\n"
         << " 16. Show statistics    17. Load demo data\n"
         << "  0. Exit\n"
         << "=================================================\n";
}

int main() {
    int choice;
    do {
        printMenu();
        choice = readInt("Choose: ", 0, 17);
        switch (choice) {
        case 1: {
            int id = readInt("Hall ID (1-9999): ", 1, 9999);
            string name = readLine("Hall name: ");
            int cap = readInt("Capacity (1-500): ", 1, 500);
            addHall(id, name, cap);
            break;
        }
        case 2: removeHall(readInt("Hall ID to remove: ", 1, 9999)); break;
        case 3: hallDisplay(); break;
        case 4: showHallSeatMap(readInt("Hall ID: ", 1, 9999)); break;
        case 5: {
            int by = readInt("Sort by 1) free seats  2) hall ID: ", 1, 2);
            showHallsSorted(by == 1);
            break;
        }
        case 6: {
            int id = readInt("Student ID (1-99999): ", 1, 99999);
            string name = readLine("Student name: ");
            registerStudent(id, name);
            break;
        }
        case 7: showWaitingQueue(); break;
        case 8: searchStudent(readInt("Student ID: ", 1, 99999)); break;
        case 9: {
            int id = readInt("Student ID: ", 1, 99999);
            if (bstSearch(id) == NULL) { cout << "  [!] Student not found." << endl; break; }
            updateStudentName(id, readLine("New name: "));
            break;
        }
        case 10: deleteStudent(readInt("Student ID: ", 1, 99999)); break;
        case 11: listStudents(readInt("1) Inorder  2) Preorder  3) Postorder: ", 1, 3)); break;
        case 12: allocateNext(); break;
        case 13: {
            int id = readInt("Student ID: ", 1, 99999);
            int h = readInt("Target hall ID: ", 1, 9999);
            moveStudent(id, h);
            break;
        }
        case 14: undoLast(); break;
        case 15: showHistory(); break;
        case 16: showStats(); break;
        case 17: loadDemo(); break;
        case 0: cout << "Goodbye!" << endl; break;
        }
    } while (choice != 0);
    return 0;
}
