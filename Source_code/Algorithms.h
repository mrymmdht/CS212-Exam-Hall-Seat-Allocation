// ============================================================
// Algorithms.h  -  Member 5
// Insertion Sort, used to order halls.
// Why Insertion Sort?  The number of halls is small (tens, not
// millions), the code is short and easy to explain, it is
// stable, and it is fast (O(n)) when the data is almost sorted.
// Time: best O(n), average/worst O(n^2).   Extra space: O(1).
// ============================================================
#pragma once
#include "Models.h"

// byFreeSeats = true  -> most free seats first
// byFreeSeats = false -> hall id ascending
void insertionSortHalls(Hall** arr, int n, bool byFreeSeats) {
    for (int i = 1; i < n; i++) {
        Hall* key = arr[i];
        int j = i - 1;
        while (j >= 0 && (byFreeSeats ? hallFreeSeats(*arr[j]) < hallFreeSeats(*key)
                                      : arr[j]->id > key->id)) {
            arr[j + 1] = arr[j];     // shift right
            j--;
        }
        arr[j + 1] = key;
    }
}
