# 0012 - Number of Ways

## Problem Information

- **Source:** Codeforces 466C
- **Rating:** 1700

You are given an array of n integers. Count the number of ways to split
the array into three contiguous, non-empty parts such that the sum of
elements in each part is equal.

## Related Topics

- [DS010 - Prefix Sum](../../../../topics/data-structures/DS010-prefix-sum/README.md)

## Solution Idea

Let `totalSum` be the sum of the whole array. If `totalSum` is not
divisible by 3, the answer is immediately 0, since three equal integer
parts can't sum to it.

Build the prefix sum array. Each part must sum to `totalSum / 3`. This
means we're looking for a pair of split points `(i, j)` with `i < j < n`
such that:

- `prefix[i] == totalSum / 3` (end of the first part)
- `prefix[j] == 2 * totalSum / 3` (end of the second part)

The third part is then guaranteed to sum to `totalSum / 3` as well.

To count valid pairs efficiently, scan the prefix array once while
keeping a running count of how many *upcoming* positions still hold the
value `2 * totalSum / 3` (i.e., valid `j` candidates that haven't been
passed yet). Whenever the current position holds `totalSum / 3` (a valid
`i`), add the current count to the answer — this naturally enforces
`i < j` without a second nested loop.

**Special case:** if `totalSum == 0`, both target sums become identical
(`0`), so the two-target approach above breaks down (every zero-sum
prefix would satisfy both conditions at once, which double-counts).
Instead, count how many prefix positions equal 0 across the whole array,
exclude the last one (position `n`, which can only ever be the end
boundary, never a split point), and choose any 2 of the remaining
positions as `(i, j)` — order between them doesn't matter since both
targets are equal.

## Common Mistake Highlighted

An earlier draft counted occurrences of `prefix[i] == target1` and
`prefix[j] == target2` separately across the whole array and multiplied
the two counts together. This overcounts: it pairs every `target1`
occurrence with every `target2` occurrence, including cases where the
`target2` position comes *before* the `target1` position, which isn't a
valid split. The fix was to track only the `target2` positions that
still lie ahead of the current scan position, so every counted pair
respects `i < j` by construction.

## Complexity Analysis

- **Time:** O(n) — the array is scanned a constant number of times.
- **Space:** O(n) — for the prefix sum array.
