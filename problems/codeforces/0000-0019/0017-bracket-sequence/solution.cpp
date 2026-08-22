// Source: Codeforces 223A - Bracket Sequence
// Approach: Scan the string once while maintaining a stack of unmatched
// characters. Whenever a bracket is matched, extend the length of the
// current contiguous valid run. When a run ends (a new unmatched opening
// bracket appears, or the string ends), store it. If a newly finished run
// sits immediately next to a previously stored run, merge them into a
// single longer run. At the end, pick the run with the most matched ']'
// characters (breaking ties by picking the longer run), since the goal is
// to maximize the number of '[' brackets kept.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // pendingStack holds every character that has not been matched yet:
    // this includes unmatched opening brackets, and also any closing
    // bracket that could not be matched (pushed as a "blocker" so that a
    // later run is never merged across it — its type will never match a
    // future closing bracket, since matching requires the top of the
    // stack to be an opening bracket).
    string pendingStack = "";

    // currentPairCount: number of matched bracket pairs in the run
    // currently being built.
    // currentSquareCount: number of those matched pairs that are '[' ']'
    // pairs specifically (this is what we ultimately want to maximize).
    int currentPairCount = 0;
    int currentSquareCount = 0;

    // bestPairCount / bestSquareCount / bestEndIndex describe the best
    // completed run found so far.
    int bestPairCount = 0;
    int bestSquareCount = 0;
    int bestEndIndex = 0;

    // completedRuns stores finished runs as (squareCount, pairCount,
    // endIndex) tuples, most recently finished run on top. A run is kept
    // here only while it is still eligible to be merged with a run that
    // is contiguous right after it.
    vector<tuple<int, int, int>> completedRuns;

    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] == '(' || s[i] == '[') {
            // Starting a new potential match: push it as unmatched for now.
            pendingStack.push_back(s[i]);

            // Any run built up before this point is now finished, since
            // this new opening bracket breaks the contiguous run (it is
            // not yet matched itself).
            if (currentPairCount != 0) {
                completedRuns.push_back({currentSquareCount, currentPairCount, i - 1});
                currentSquareCount = 0;
                currentPairCount = 0;
            }
        } else if (!pendingStack.empty() &&
                   ((pendingStack.back() == '(' && s[i] == ')') ||
                    (pendingStack.back() == '[' && s[i] == ']'))) {
            // The current character matches the most recent unmatched
            // opening bracket: extend the current run by one pair.
            if (s[i] == ']')
                currentSquareCount++;
            currentPairCount++;
            pendingStack.pop_back();

            // If the run that was completed just before this one ends
            // exactly where the current run starts, they are contiguous
            // in the original string, so merge them into one run.
            if (!completedRuns.empty()) {
                auto [prevSquareCount, prevPairCount, prevEndIndex] = completedRuns.back();
                if (i - currentPairCount * 2 == prevEndIndex) {
                    currentSquareCount += prevSquareCount;
                    currentPairCount += prevPairCount;
                    completedRuns.pop_back();
                }
            }
        } else {
            // Either the stack is empty, or the top does not match this
            // closing bracket: this character cannot be part of any valid
            // sequence. Push it as a "blocker" so future runs are never
            // merged across it, and finish the current run (if any).
            pendingStack.push_back(s[i]);
            if (currentPairCount != 0) {
                completedRuns.push_back({currentSquareCount, currentPairCount, i - 1});
                currentSquareCount = 0;
                currentPairCount = 0;
            }
        }
    }

    // Flush whatever run was still being built when the string ended.
    if (currentPairCount != 0) {
        completedRuns.push_back({currentSquareCount, currentPairCount, (int)s.length() - 1});
        currentPairCount = 0;
    }

    // Pick the run with the most '[' pairs, breaking ties by total length.
    for (auto [squareCount, pairCount, endIndex] : completedRuns) {
        if (squareCount > bestSquareCount) {
            bestSquareCount = squareCount;
            bestPairCount = pairCount;
            bestEndIndex = endIndex;
        } else if (squareCount == bestSquareCount && pairCount > bestPairCount) {
            bestPairCount = pairCount;
            bestEndIndex = endIndex;
        }
    }

    cout << bestSquareCount << "\n";
    cout << s.substr(bestEndIndex - bestPairCount * 2 + 1, bestPairCount * 2) << "\n";

    return 0;
}
