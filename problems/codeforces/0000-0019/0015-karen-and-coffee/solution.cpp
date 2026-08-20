// Codeforces 816B - Karen and Coffee
// Approach: each recipe is a range-add of +1 over a temperature range.
// A difference array turns all n recipes into O(1) updates; one prefix
// sum recovers how many recipes recommend each temperature. A second
// prefix sum over "is this temperature admissible" (count >= k) answers
// each query in O(1).
#include <bits/stdc++.h>
using namespace std;

const int MAX_TEMP = 200000;

// Applies "add 1 to every temperature in [l, r]" in O(1) via a difference array.
void applyRangeIncrement(vector<int> &diff, int l, int r) {
    diff[l]++;
    diff[r + 1]--;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, q;
    cin >> n >> k >> q;

    vector<int> diff(MAX_TEMP + 2, 0); // +2: safe index for r+1 up to MAX_TEMP + 1
    for (int i = 0; i < n; i++) {
        int l, r;
        cin >> l >> r;
        applyRangeIncrement(diff, l, r);
    }

    // recipeCount[temp] = number of recipes recommending this temperature.
    vector<int> recipeCount(MAX_TEMP + 1, 0);
    // admissiblePrefix[temp] = number of admissible temperatures in [1, temp].
    vector<int> admissiblePrefix(MAX_TEMP + 1, 0);
    for (int temp = 1; temp <= MAX_TEMP; temp++) {
        recipeCount[temp] = recipeCount[temp - 1] + diff[temp];
        admissiblePrefix[temp] = admissiblePrefix[temp - 1] + (recipeCount[temp] >= k ? 1 : 0);
    }

    for (int i = 0; i < q; i++) {
        int lo, hi;
        cin >> lo >> hi;
        cout << admissiblePrefix[hi] - admissiblePrefix[lo - 1] << "\n";
    }

    return 0;
}
