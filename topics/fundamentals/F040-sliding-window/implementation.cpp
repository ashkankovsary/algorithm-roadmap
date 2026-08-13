// F040 - Sliding Window
// Demonstrates the two most common shapes of the sliding window
// technique on a generic array of non-negative integers:
//   1) smallestWindowAtLeast: smallest contiguous window whose sum
//      is >= target (shrink with `while`, since multiple shrink
//      steps may be needed per expansion).
//   2) largestWindowAtMost: largest contiguous window whose sum is
//      <= target (shrink with `if` inside the outer loop, since the
//      outer loop itself provides repetition across values of right).
#include <bits/stdc++.h>
using namespace std;

// Returns the length of the smallest contiguous window whose sum is
// >= target. Returns 0 if no such window exists.
int smallestWindowAtLeast(const vector<int>& arr, long long target) {
    int left = 0;
    long long currentSum = 0;
    int best = INT_MAX;

    for (int right = 0; right < (int)arr.size(); right++) {
        currentSum += arr[right]; // expand the window

        while (currentSum >= target) { // shrink while still valid
            best = min(best, right - left + 1);
            currentSum -= arr[left];
            left++;
        }
    }

    return (best == INT_MAX) ? 0 : best;
}

// Returns the length of the largest contiguous window whose sum is
// <= target. Returns 0 if even a single element exceeds target.
int largestWindowAtMost(const vector<int>& arr, long long target) {
    int left = 0;
    long long currentSum = 0;
    int best = 0;

    for (int right = 0; right < (int)arr.size(); right++) {
        currentSum += arr[right]; // expand the window

        if (currentSum > target) { // shrink by one step; the outer
            currentSum -= arr[left]; // loop provides repetition
            left++;
        }

        best = max(best, right - left + 1);
    }

    return best;
}

int main() {
    vector<int> arr1 = {2, 3, 1, 2, 4, 3};
    cout << smallestWindowAtLeast(arr1, 7) << "\n";
    // Expected output: 2   (the window [4, 3] has sum 7)

    vector<int> arr2 = {1, 1, 1, 1};
    cout << smallestWindowAtLeast(arr2, 10) << "\n";
    // Expected output: 0   (no window reaches sum 10)

    vector<int> arr3 = {1, 2, 1, 0, 1, 1, 0};
    cout << largestWindowAtMost(arr3, 4) << "\n";
    // Expected output: 5   (the window [1, 0, 1, 1, 0] has sum 3,
    // and no valid window of length 6 or 7 has sum <= 4)

    return 0;
}
