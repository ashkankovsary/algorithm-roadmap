// Codeforces 295A - Greg and Array
// Approach: double difference array. First, a difference array over the
// operation indices turns the k queries into an exact "how many times was
// each operation triggered" count in O(m + k). Then each operation is
// applied once to a difference array over the original elements, scaled by
// that count, and a final prefix sum reconstructs the answer in O(n + m).
#include <bits/stdc++.h>
using namespace std;

// Applies "add k to every index in [l, r]" in O(1) via a difference array.
void applyRangeIncrement(vector<long long> &diff, int l, int r, long long k) {
    diff[l] += k;
    diff[r + 1] -= k;
}

// Reconstructs the actual array from a difference array (prefix sum).
vector<long long> prefixSum(const vector<long long> &diff) {
    int n = diff.size();
    vector<long long> result(n);
    result[0] = diff[0];
    for (int i = 1; i < n; i++)
        result[i] = result[i - 1] + diff[i];
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    // arrayDiff is the difference array of the original array.
    vector<long long> arrayDiff(n + 1, 0);
    long long prev = 0;
    for (int i = 0; i < n; i++) {
        long long value;
        cin >> value;
        arrayDiff[i] = value - prev; // diff[0] = a[0] since prev starts at 0
        prev = value;
    }

    // Each operation adds d to range [l, r]. We don't know yet how many
    // times each operation will be applied, so just store them for now.
    vector<tuple<int, int, long long>> operations(m);
    for (int i = 0; i < m; i++)
        cin >> get<0>(operations[i]) >> get<1>(operations[i]) >> get<2>(operations[i]);

    // operationDiff is a difference array over the *operation indices*:
    // each query "apply operations x..y once" is an O(1) range increment
    // here. After a prefix sum, operationApplyCount[i] tells us exactly
    // how many of the k queries included operation i.
    vector<long long> operationDiff(m + 1, 0);
    for (int i = 0; i < k; i++) {
        int x, y;
        cin >> x >> y;
        applyRangeIncrement(operationDiff, x - 1, y - 1, 1);
    }
    vector<long long> operationApplyCount = prefixSum(operationDiff);

    // Apply each operation once to arrayDiff, scaled by how many times it
    // was actually triggered. This avoids simulating each operation once
    // per query, which would be too slow.
    for (int i = 0; i < m; i++) {
        auto [l, r, d] = operations[i];
        applyRangeIncrement(arrayDiff, l - 1, r - 1, d * operationApplyCount[i]);
    }

    vector<long long> finalArray = prefixSum(arrayDiff);
    for (int i = 0; i < n; i++)
        cout << finalArray[i] << " ";
    cout << "\n";

    return 0;
}
