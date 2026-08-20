// Codeforces 1795C - Tea Tasting
// Approach: for each pour i, binary search (over a prefix sum of capacities)
// finds the last cup that gets completely filled. A difference-array-style
// delta records "every cup in this completely-filled range gets credited
// with its own full capacity", and the single partially-filled cup right
// after the range gets a separate point update. Unlike the two-phase
// version taught in the lesson (all updates first, one prefix-sum pass at
// the end), this fuses the update and the running reconstruction into a
// single left-to-right pass, since pours are processed in the same order
// as the cups themselves.
#include <bits/stdc++.h>
using namespace std;

// Binary searches for the last cup (1-indexed) that gets *completely*
// filled by a pour of `pourAmount` starting at cup `startCup`.
// canFullyFill(startCup, mid, pourAmount) checks whether the pour is
// enough to completely fill every cup from startCup through mid.
int findLastFullyFilledCup(int startCup, int n, long long pourAmount,
                            function<bool(int, int, long long)> canFullyFill) {
    if (!canFullyFill(startCup, startCup, pourAmount))
        return startCup - 2; // Not even the very first cup gets fully filled.

    int lo = startCup, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (canFullyFill(startCup, mid, pourAmount))
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo - 1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> pour(n);
        for (int i = 0; i < n; i++)
            cin >> pour[i];

        vector<long long> capacity(n);
        vector<long long> capacityPrefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            cin >> capacity[i];
            capacityPrefix[i + 1] = capacityPrefix[i] + capacity[i];
        }

        // delta[i].first  = change in "how many pours fully fill cup i".
        // delta[i].second = change in leftover (partial-fill) amount at cup i.
        vector<pair<long long, long long>> delta(n + 1, {0, 0});

        auto canFullyFill = [&](int startCup, int mid, long long pourAmount) {
            return pourAmount > capacityPrefix[mid] - capacityPrefix[startCup - 1];
        };

        for (int i = 0; i < n; i++) {
            int lastFull = findLastFullyFilledCup(i + 1, n, pour[i], canFullyFill);

            // Range-increment "fully filled" count for [i, lastFull], fused
            // with the running reconstruction: delta[i].first already holds
            // any pending decrement from an earlier pour's boundary landing
            // exactly here, so adding 1 + delta[i-1].first both starts this
            // pour's range and continues the running total in one step.
            delta[i].first += (i == 0) ? 1 : 1 + delta[i - 1].first;
            delta[lastFull + 1].first--;

            // The single cup right after the fully-filled range gets
            // whatever tea is left over from this pour.
            delta[lastFull + 1].second += pour[i] - (capacityPrefix[lastFull + 1] - capacityPrefix[i]);
        }

        for (int i = 0; i < n; i++)
            cout << capacity[i] * delta[i].first + delta[i].second << " ";
        cout << "\n";
    }

    return 0;
}
