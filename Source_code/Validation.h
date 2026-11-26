// ============================================================
// Validation.h  -  Member 5
// Safe console input: the program never crashes when the user
// types letters, empty text or out-of-range numbers.
// ============================================================
#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

int readInt(string prompt, int lo, int hi) {
    while (true) {
        cout << prompt;
        int v;
        if (cin >> v) {
            cin.ignore(10000, '\n');
            if (v >= lo && v <= hi) return v;
            cout << "  [!] Number must be between " << lo << " and " << hi << "." << endl;
        } else {
            if (cin.eof()) exit(0);
            cout << "  [!] Invalid input, please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

string readLine(string prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) exit(0);
        size_t a = s.find_first_not_of(" \t");
        if (a == string::npos) {
            cout << "  [!] Input cannot be empty." << endl;
            continue;
        }
        size_t b = s.find_last_not_of(" \t");
        return s.substr(a, b - a + 1);
    }
}
