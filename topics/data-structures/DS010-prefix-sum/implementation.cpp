// DS010 - Prefix Sum
// Clean reference implementation demonstrating how to build a prefix
// sum array and answer range-sum queries in O(1) after O(n) preprocessing.

#include <bits/stdc++.h>
using namespace std;

// Builds a 1-indexed prefix sum array from a 0-indexed input array.
// prefix[i] = sum of arr[0..i-1] (i.e., the first i elements)
// prefix[0] = 0 acts as padding so range sums starting at index 0
// don't need a special case.
vector<long long> buildPrefixSum(const vector<int>& arr) {
    int n = arr.size();
    vector<long long> prefix(n + 1, 0);

    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + arr[i];
    }

    return prefix;
}

// Returns the sum of arr[l..r] (inclusive, 0-indexed) using the
// precomputed prefix array. Runs in O(1).
long long rangeSum(const vector<long long>& prefix, int l, int r) {
    return prefix[r + 1] - prefix[l];
}

int main() {
    vector<int> arr = {3, 1, 4, 1, 5};
    vector<long long> prefix = buildPrefixSum(arr);

    // prefix should be: [0, 3, 4, 8, 9, 14]

    cout << rangeSum(prefix, 1, 3) << "\n"; // expected: 6  (1 + 4 + 1)
    cout << rangeSum(prefix, 0, 4) << "\n"; // expected: 14 (whole array)
    cout << rangeSum(prefix, 2, 2) << "\n"; // expected: 4  (single element)

    return 0;
}
