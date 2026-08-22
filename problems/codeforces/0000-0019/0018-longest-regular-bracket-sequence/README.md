# 0018 - Longest Regular Bracket Sequence

## Problem Information

- **Source:** Codeforces 5C
- **Rating:** 1900
- Given a string made only of `(` and `)`, find the length of the longest
  contiguous substring that forms a valid, correctly nested bracket
  sequence, and count how many substrings of that maximum length exist.

## Related Topics

- [DS025 - Stack](../../../../topics/data-structures/DS025-stack/README.md)

## Solution Idea

Scan the string once while keeping a stack of unmatched `(` characters.
Whenever the current `)` matches the `(` on top of the stack, it extends
the length of the contiguous valid run currently being built.

A run ends whenever a new unmatched `(` appears or an unmatched `)` is
found — at that point, the finished run is recorded together with the
index it ends at. If a later run turns out to end exactly where an
earlier recorded run starts, the two runs are contiguous in the original
string and get merged into a single, longer run.

Once the whole string has been scanned, the longest recorded run gives the
answer's length, and the number of runs matching that length gives the
count. If no valid pair was ever found, the length is 0 and the count is
reported as 1, per the problem's required output format.

## Complexity Analysis

- **Time:** O(n), each character is pushed and popped from the stack at
  most once.
- **Space:** O(n), for the stack and the list of completed runs.
