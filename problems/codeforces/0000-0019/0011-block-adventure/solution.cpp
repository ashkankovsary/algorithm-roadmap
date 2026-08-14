// Codeforces 1200B - Block Adventure
// Single left-to-right pass over the columns. At each gap between two
// adjacent columns, either the height difference already fits within the
// allowed jump (in which case leftover height can be banked as blocks),
// or blocks already in the bag are spent to close the remaining gap. If
// neither is enough, the goal is unreachable.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        // n: number of columns, bagBlocks: blocks initially carried,
        // maxDiff: largest height difference the character can jump.
        int n, bagBlocks, maxDiff;
        cin >> n >> bagBlocks >> maxDiff;

        vector<int> heights(n);
        for (int i = 0; i < n; i++)
            cin >> heights[i];

        bool canReach = true;
        for (int i = 0; i < n - 1; i++) {
            if (heights[i] + maxDiff >= heights[i + 1]) {
                // Already close enough to step to the next column.
                // Pick up any surplus blocks, limited by the column's own height.
                bagBlocks += min(heights[i] + maxDiff - heights[i + 1], heights[i]);
            } else if (heights[i] + maxDiff + bagBlocks >= heights[i + 1]) {
                // Not close enough on its own; spend blocks from the bag
                // to raise the current column until the gap is small enough.
                bagBlocks -= heights[i + 1] - heights[i] - maxDiff;
            } else {
                // Even using every block in the bag, the gap is too large.
                canReach = false;
                break;
            }
        }

        // Every gap was crossable, or we broke out early on a gap that wasn't.
        cout << (canReach ? "YES" : "NO") << '\n';
    }

    return 0;
}
