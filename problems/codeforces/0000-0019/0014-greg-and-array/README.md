# 0014 - Greg and Array

## Problem Information

- **Source:** Codeforces 295A
- **Rating:** 1400

Greg has an array of `n` numbers and a list of `m` range-add operations,
where each operation adds some value `d` to every element in a range
`[l, r]`. Then he receives `k` queries, and each query specifies a range
of *operation indices* `[x, y]`, meaning every operation from `x` to `y`
should be applied once, in order. After processing all `k` queries, the
final array (with every triggered operation applied) must be printed.

## Related Topics

- [DS020 - Difference Array](../../../../topics/data-structures/DS020-difference-array/README.md)

## Solution Idea

A single difference array is not enough here, because the same operation
can be triggered by many different queries, and simulating each trigger
individually would be too slow. The trick is to apply the difference
array technique **twice**:

1. First, build a difference array over the *operation indices*
   (size `m + 1`). Each of the `k` queries just marks "apply operations
   `x` to `y` once more" as a range increment on this array. After a
   single prefix-sum pass, this gives the exact number of times each
   operation was triggered.
2. Now that we know how many times each operation was triggered, we no
   longer need to process queries at all. Each operation `i` becomes a
   single range-add of `d_i * (times triggered)` on the original array's
   difference array. Applying all `m` operations this way, followed by
   one more prefix-sum pass, produces the final array.

This avoids ever touching an element or an operation more than a
constant number of times, regardless of how many queries or how wide
the ranges are.

## Complexity Analysis

- **Time:** O(n + m + k) — building and reconstructing both difference
  arrays, plus one O(1) update per query and per operation.
- **Space:** O(n + m) — one difference array for the elements, one for
  the operations.
