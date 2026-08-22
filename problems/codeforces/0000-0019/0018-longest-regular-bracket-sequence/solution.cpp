// Source: Codeforces 5C - Longest Regular Bracket Sequence
// Approach: Scan the string once while maintaining a stack of unmatched
// '(' characters. Whenever a matched pair is found, extend the length of
// the current contiguous valid run. When a run ends (a new unmatched '('
// appears, an unmatched ')' is found, or the string ends), store it. If a
// newly finished run sits immediately next to a previously stored run,
// merge them into a single longer run. At the end, report the length of
// the longest run found and how many times that length occurs.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // pendingStack holds every unmatched '(' seen so far.
    string pendingStack = "";

    // currentPairCount: number of matched pairs in the run currently
    // being built.
    int currentPairCount = 0;

    // bestPairCount: length (in pairs) of the longest completed run found
    // so far. bestRunCount: how many completed runs achieve that length.
    int bestPairCount = 0;
    int bestRunCount = 0;

    // completedRuns stores finished runs as (pairCount, endIndex) pairs,
    // most recently finished run on top. A run is kept here only while it
    // is still eligible to be merged with a run that is contiguous right
    // after it.
    vector<pair<int, int>> completedRuns;

    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '(') {
            // Starting a new potential match: push it as unmatched for now.
            pendingStack.push_back(s[i]);

            // Any run built up before this point is now finished, since
            // this new '(' breaks the contiguous run (it is not matched
            // itself yet).
            if (currentPairCount != 0) {
                completedRuns.push_back({currentPairCount, i - 1});
                currentPairCount = 0;
            }
        } else if (!pendingStack.empty() && pendingStack.back() == '(') {
            // ')' matches the most recent unmatched '(': extend the
            // current run by one pair.
            currentPairCount++;
            pendingStack.pop_back();

            // If the run completed just before this one ends exactly
            // where the current run starts, they are contiguous in the
            // original string, so merge them into one run.
            if (!completedRuns.empty() && i - currentPairCount * 2 == completedRuns.back().second) {
                currentPairCount += completedRuns.back().first;
                completedRuns.pop_back();
            }
        } else if (currentPairCount != 0) {
            // An unmatched ')' with nothing on the stack to match: the
            // current run ends here. No blocker needs to be pushed, since
            // the stack being empty already prevents any incorrect merge.
            completedRuns.push_back({currentPairCount, i - 1});
            currentPairCount = 0;
        }
    }

    // Flush whatever run was still being built when the string ended.
    if (currentPairCount != 0) {
        completedRuns.push_back({currentPairCount, (int)s.length() - 1});
        currentPairCount = 0;
    }

    // Find the longest run length, and count how many runs reach it.
    for (auto run : completedRuns) {
        if (run.first > bestPairCount) {
            bestRunCount = 1;
            bestPairCount = run.first;
        } else if (run.first == bestPairCount) {
            bestRunCount++;
        }
    }

    // If no valid pair was ever found, the answer is length 0, count 1,
    // per the problem's expected output format.
    if (bestPairCount == 0)
        bestRunCount = 1;

    cout << bestPairCount * 2 << " " << bestRunCount << "\n";

    return 0;
}
