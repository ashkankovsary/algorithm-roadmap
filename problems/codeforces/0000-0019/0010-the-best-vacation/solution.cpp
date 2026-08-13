// Codeforces 1358D - The Best Vacation
// Sliding window over a cyclically repeating array, using triangular
// numbers to score consecutive runs, with an O(1) jump to skip whole
// cycles instead of advancing one day at a time.
#include <bits/stdc++.h>
using namespace std;

// Sum of 1 + 2 + ... + a (triangular number). Used to score a run of
// consecutive days of length a, since day j of a run is worth j.
long long triangularSum(long long a) {
    return (a + 1) * a / 2;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    // Total length and total score of one full cycle of the array.
    long long cycleSum = 0, cycleScore = 0;
    for (int i = 0; i < n; i++) {
        cycleSum += a[i];
        cycleScore += triangularSum(a[i]);
    }

    long long left = 0, right = 0;
    long long windowSum = 0, windowScore = 0, best = 0;

    while (left < n) {
        // If a whole extra cycle still fits within the budget x, skip it
        // in O(1) instead of adding one day at a time. This keeps the
        // total number of "slow" steps bounded by O(n).
        if (windowSum + cycleSum <= x) {
            long long cycles = (x - windowSum) / cycleSum;
            windowSum += cycles * cycleSum;
            windowScore += cycles * cycleScore;
            right += cycles * n;
        }

        windowSum += a[right % n];
        windowScore += triangularSum(a[right % n]);

        // Shrink from the left while the window exceeds the budget.
        while (x <= windowSum) {
            // If removing the current leftmost day still keeps the
            // window within budget, this is a candidate: consider
            // "cutting into" the day about to leave, capturing the
            // best score achievable for a window whose length is
            // exactly x.
            if (windowSum - a[left % n] <= x)
                best = max(best, windowScore - triangularSum(windowSum - x));

            windowScore -= triangularSum(a[left % n]);
            windowSum -= a[left % n];
            left++;
        }
        right++;
    }

    // If the window never reached the budget x even once, the whole
    // accumulated score is the best possible answer.
    best = (best == 0) ? windowScore : best;

    cout << best << "\n";
    return 0;
}
