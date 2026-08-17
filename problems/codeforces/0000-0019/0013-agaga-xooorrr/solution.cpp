// Source: Codeforces 1516B - AGAGA XOOORRR
// Approach: Build a prefix XOR array over the input array. Any k-piece split
// with equal XOR per piece must have all pieces equal to the array's total
// XOR (since XOR-ing k copies of the same value v gives v when k is odd,
// which is the case here for both k = 2 and k = 3). For k = 2, this reduces
// to simply checking whether the total XOR is 0. For k = 3, we scan the
// prefix XOR array once looking for a prefix that equals the total XOR
// (marks the end of piece 1), followed later by a prefix that equals 0
// (marks the end of piece 2, since piece1 XOR piece2 = totalXor XOR 0).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n);
        // prefixXor[i] = a[0] ^ a[1] ^ ... ^ a[i-1]; prefixXor[0] = 0.
        vector<long long> prefixXor(n + 1, 0);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
            prefixXor[i + 1] = prefixXor[i] ^ a[i];
        }

        // XOR of the whole array. If we split into k equal-XOR pieces,
        // XOR-ing all pieces together always yields this value.
        long long totalXor = prefixXor[n];

        if (totalXor == 0) {
            // Splitting into exactly 2 pieces works whenever the total XOR
            // is 0: piece1 XOR piece2 = totalXor = 0 means piece1 == piece2.
            cout << "YES\n";
        } else {
            // Look for a valid 3-piece split. Piece boundaries are at some
            // index i1 (end of piece 1) and i2 (end of piece 2), with
            // 0 < i1 < i2 < n. Each piece must XOR to totalXor:
            //   piece1 = prefixXor[i1] ^ prefixXor[0]      = totalXor
            //     => prefixXor[i1] must equal totalXor
            //   piece2 = prefixXor[i2] ^ prefixXor[i1]     = totalXor
            //     => prefixXor[i2] must equal 0 (since prefixXor[i1] = totalXor)
            //   piece3 = prefixXor[n]  ^ prefixXor[i2]     = totalXor
            //     => automatically satisfied once piece2's condition holds,
            //        since prefixXor[n] = totalXor
            // So we just need, in order: a prefix equal to totalXor,
            // followed later by a prefix equal to 0.
            bool foundTotalXorPrefix = false;
            bool foundZeroAfter = false;

            for (int i = 0; i <= n; i++) {
                if (prefixXor[i] == totalXor) {
                    // Marks a candidate end for piece 1. Note that i = 0
                    // can never match here since totalXor != 0 in this
                    // branch, so piece 1 is guaranteed non-empty.
                    foundTotalXorPrefix = true;
                } else if (prefixXor[i] == 0 && foundTotalXorPrefix) {
                    // Marks a valid end for piece 2, found strictly after
                    // piece 1's end (the "else" ensures this isn't the same
                    // index as the match above). Since totalXor != 0, this
                    // can never trigger at i = n (prefixXor[n] = totalXor),
                    // so piece 3 is guaranteed non-empty too.
                    foundZeroAfter = true;
                    break;
                }
            }

            cout << (foundZeroAfter ? "YES" : "NO") << "\n";
        }
    }

    return 0;
}
