#include <bits/stdc++.h>
using namespace std;

// Demonstrates core array (std::vector) operations:
// access, linear search, insertion, deletion, and appending.

void printArray(const vector<int>& arr) {
    for (int x : arr) cout << x << ' ';
    cout << '\n';
}

int accessElement(const vector<int>& arr, int index) {
    return arr[index]; // O(1) access
}

int linearSearch(const vector<int>& arr, int target) {
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] == target) return i;
    }
    return -1;
}

void insertAt(vector<int>& arr, int index, int value) {
    arr.insert(arr.begin() + index, value); // O(n), shifts elements right
}

void eraseAt(vector<int>& arr, int index) {
    arr.erase(arr.begin() + index); // O(n), shifts elements left
}

int main() {
    vector<int> arr = {10, 20, 30, 40, 50};

    printArray(arr); // Expected: 10 20 30 40 50

    cout << accessElement(arr, 2) << '\n'; // Expected: 30

    cout << linearSearch(arr, 40) << '\n'; // Expected: 3
    cout << linearSearch(arr, 99) << '\n'; // Expected: -1 (not found)

    insertAt(arr, 2, 99);
    printArray(arr); // Expected: 10 20 99 30 40 50

    eraseAt(arr, 0);
    printArray(arr); // Expected: 20 99 30 40 50

    arr.push_back(100); // O(1) amortized
    printArray(arr); // Expected: 20 99 30 40 50 100

    return 0;
}
