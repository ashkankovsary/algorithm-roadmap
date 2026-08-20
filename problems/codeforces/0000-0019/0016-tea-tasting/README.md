# 0016 - Tea Tasting

## Problem Information

- **Source:** Codeforces 1795C
- **Rating:** 1500

There are `n` cups with capacities `b_1, ..., b_n`. On step `i`, an
amount `a_i` of tea is poured starting at cup `i`: cup `i` is filled up
to its remaining capacity, and any leftover tea carries over to fill
cup `i+1`, and so on, until the tea runs out or the last cup is
reached. For each cup, determine the total amount of tea it ends up
with after all `n` steps.

## Related Topics

- [DS020 - Difference Array](../../../../topics/data-structures/DS020-difference-array/README.md)
- [F030 - Binary Search on Answer](../../../../topics/fundamentals/F030-binary-search-on-answer/README.md)

## Solution Idea

For a pour starting at cup `i`, the cups it *completely* fills form a
contiguous prefix of the remaining cups, since capacities only need to
be summed in order. Binary search (using a prefix sum of capacities)
finds the last cup that gets completely filled by pour `i` in
O(log n). One cup beyond that boundary may receive a partial,
leftover amount; every cup after that receives nothing from this pour.

Simulating this directly for every pour would revisit the same cups
many times across different pours. Instead, a difference array is used
to record, for every pour, "every cup in this completely-filled range
gets credited with its own full capacity", using a range update instead
of updating each cup individually. The single leftover cup (if any) is
handled separately, since it only ever affects one index and does not
need a range update. A final prefix-sum-style pass turns these deltas
into, for every cup, how many pours filled it completely plus any
leftover contribution, giving the answer directly.

## Complexity Analysis

- **Time:** O(n log n) per test case — each of the `n` pours performs a
  binary search over the remaining cups.
- **Space:** O(n) — capacities, their prefix sum, and the delta array.
