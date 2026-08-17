#include <bits/stdc++.h>
using namespace std;

// Builds the prefix XOR array.
// prefixXor[i] = arr[0] ^ arr[1] ^ ... ^ arr[i-1]
// prefixXor[0] = 0 (XOR of an empty range)
vector<int> buildPrefixXor(const vector<int>& arr) {
    int n = arr.size();
    vector<int> prefixXor(n + 1, 0);

    for (int i = 0; i < n; i++) {
        prefixXor[i + 1] = prefixXor[i] ^ arr[i];
    }

    return prefixXor;
}

// Returns XOR of arr[l..r] (inclusive) using the prefix XOR array.
// Relies on prefixXor[r+1] ^ prefixXor[l] cancelling out arr[0..l-1].
int rangeXor(const vector<int>& prefixXor, int l, int r) {
    return prefixXor[r + 1] ^ prefixXor[l];
}

int main() {
    vector<int> arr = {4, 2, 7, 1, 5, 3};

    vector<int> prefixXor = buildPrefixXor(arr);

    // Query: XOR of arr[1..4] -> 2 ^ 7 ^ 1 ^ 5 = 1
    cout << rangeXor(prefixXor, 1, 4) << "\n"; // expected: 1

    // Query: XOR of arr[0..5] -> XOR of the whole array = 4^2^7^1^5^3 = 6
    cout << rangeXor(prefixXor, 0, 5) << "\n"; // expected: 6

    // Query: single element -> arr[3] = 1
    cout << rangeXor(prefixXor, 3, 3) << "\n"; // expected: 1

    return 0;
}
