# 0015 - Karen and Coffee

## Problem Information

- **Source:** Codeforces 816B
- **Rating:** 1400

There are `n` recipes, each recommending a temperature range `[l, r]`
for brewing coffee. A temperature is considered *admissible* if at
least `k` recipes recommend it. Given `q` queries, each asking for a
temperature range `[a, b]`, count how many admissible temperatures lie
within that range.

## Related Topics

- [DS020 - Difference Array](../../../../topics/data-structures/DS020-difference-array/README.md)

## Solution Idea

Each recipe is exactly a range-add of `+1` over `[l, r]` on an array
indexed by temperature. Instead of applying all `n` recipes directly
(which would be too slow for wide ranges), each recipe is turned into a
single O(1) update on a difference array. After all `n` recipes are
applied, one prefix-sum pass reconstructs, for every temperature, how
many recipes recommend it.

A temperature is admissible if that count is at least `k`. Building a
second prefix sum over "is this temperature admissible" turns each
query into a simple O(1) range-count lookup, the same idea used for
Range Sum Queries in DS010.

## Complexity Analysis

- **Time:** O(n + MAX_TEMP + q) — one O(1) update per recipe, one linear
  pass to reconstruct recipe counts and the admissible-count prefix sum,
  and O(1) per query.
- **Space:** O(MAX_TEMP) — the temperature range is bounded, independent
  of `n` and `q`.
