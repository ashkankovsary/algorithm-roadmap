// Codeforces 466C - Number of Ways
// Approach: prefix sums + single-pass counting.
// Split the array into 3 contiguous non-empty parts with equal sums by
// finding pairs of split points (i, j) where prefix[i] = totalSum/3 and
// prefix[j] = 2*totalSum/3, counting only pairs with i < j.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    // prefix[i] = sum of the first i elements (1-indexed, prefix[0] = 0)
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        prefix[i + 1] = prefix[i] + a[i];
    }

    long long totalSum = prefix[n];

    // If the total isn't divisible by 3, no valid split exists.
    if (totalSum % 3 != 0) {
        cout << "0\n";
        return 0;
    }

    // Special case: when the total is 0, both target sums collapse to
    // the same value (0), so the general two-target counting below
    // would double count. Handle it separately with a combinatorial count.
    if (totalSum == 0) {
        long long zeroCount = 0;
        for (int i = 1; i < n + 1; i++)
            if (prefix[i] == 0)
                zeroCount++;

        // Position n is always a zero-sum prefix here (since totalSum = 0),
        // but it can only be the final boundary, never a split point.
        // Exclude it, then choose any 2 of the remaining zero positions
        // as (i, j) - order doesn't matter since both targets are equal.
        if (zeroCount < 3)
            cout << "0\n";
        else
            cout << (zeroCount - 1) * (zeroCount - 2) / 2 << "\n";
        return 0;
    }

    long long target1 = totalSum / 3;
    long long target2 = 2 * target1;

    // First pass: count every position whose prefix sum equals target2.
    // This starts as the total count and gets decremented as we pass
    // each one during the second pass, so at any point during that scan
    // it represents "how many target2 positions are still ahead".
    long long remainingTarget2Count = 0;
    for (int i = 1; i < n + 1; i++)
        if (prefix[i] == target2)
            remainingTarget2Count++;

    long long answer = 0;
    for (int i = 1; i < n + 1; i++) {
        if (prefix[i] == target1) {
            // Every target2 position still ahead of us forms a valid
            // (i, j) pair with i < j.
            answer += remainingTarget2Count;
        } else if (prefix[i] == target2) {
            // We've now passed this target2 position, so it should no
            // longer be counted for any later target1 position.
            remainingTarget2Count--;
        }
    }

    cout << answer << "\n";

    return 0;
}
