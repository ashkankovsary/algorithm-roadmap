// DS020 - Difference Array
// Reference implementation demonstrating the core operations:
//   1. Building a difference array from an existing array.
//   2. Applying a range-add update in O(1).
//   3. Reconstructing the final array with a prefix sum in O(n).
#include <bits/stdc++.h>
using namespace std;

// Builds the difference array from an existing initial array.
// diff[i] = a[i] - a[i-1], with diff[0] = a[0].
// The array is allocated with size n + 1: the extra slot at index n stays
// 0 and exists only so that applyRangeIncrement() is always safe to call,
// even when a range extends to the last index (r = n - 1).
vector<long long> buildDifferenceArray(const vector<long long> &a) {
    int n = a.size();
    vector<long long> diff(n + 1, 0);
    diff[0] = a[0];
    for (int i = 1; i < n; i++) {
        diff[i] = a[i] - a[i - 1];
    }
    return diff;
}

// Applies "add val to every index in [l, r]" in O(1).
void applyRangeIncrement(vector<long long> &diff, int l, int r, long long val) {
    diff[l] += val;
    diff[r + 1] -= val; // safe because diff has size n + 1
}

// Reconstructs the actual array from a difference array (prefix sum).
vector<long long> reconstruct(const vector<long long> &diff) {
    int n = diff.size() - 1; // diff has n + 1 slots, the real array has n
    vector<long long> a(n);
    a[0] = diff[0];
    for (int i = 1; i < n; i++) {
        a[i] = a[i - 1] + diff[i];
    }
    return a;
}

int main() {
    // Start from an existing array: [1, 1, 1, 1, 1, 1]
    vector<long long> initial = {1, 1, 1, 1, 1, 1};
    vector<long long> diff = buildDifferenceArray(initial);

    // Apply three range updates:
    //   add 3 to [1, 4]
    //   add 2 to [2, 5]
    //   subtract 1 from [0, 2]
    applyRangeIncrement(diff, 1, 4, 3);
    applyRangeIncrement(diff, 2, 5, 2);
    applyRangeIncrement(diff, 0, 2, -1);

    vector<long long> result = reconstruct(diff);

    // Expected output: 0 3 5 6 6 3
    for (long long x : result) cout << x << " ";
    cout << "\n";

    return 0;
}
