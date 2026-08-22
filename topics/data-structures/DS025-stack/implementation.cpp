#include <bits/stdc++.h>
using namespace std;

// Push an element onto the top of the stack.
void stackPush(vector<int>& stack, int value) {
    stack.push_back(value);
}

// Remove the top element from the stack.
// Assumes the stack is not empty (check with stackEmpty first).
void stackPop(vector<int>& stack) {
    stack.pop_back();
}

// Return the value of the top element without removing it.
// Assumes the stack is not empty (check with stackEmpty first).
int stackTop(const vector<int>& stack) {
    return stack.back();
}

// Check whether the stack has no elements.
bool stackEmpty(const vector<int>& stack) {
    return stack.empty();
}

int main() {
    vector<int> stack;

    stackPush(stack, 10);
    stackPush(stack, 20);
    stackPush(stack, 30);

    cout << stackTop(stack) << "\n"; // Expected: 30

    stackPop(stack);
    cout << stackTop(stack) << "\n"; // Expected: 20

    stackPush(stack, 40);
    cout << stackTop(stack) << "\n"; // Expected: 40

    while (!stackEmpty(stack)) {
        cout << stackTop(stack) << " ";
        stackPop(stack);
    }
    cout << "\n"; // Expected: 40 20 10

    return 0;
}
