# DS010 - Prefix Sum

## Overview

Prefix Sum is a preprocessing technique that builds an auxiliary array
storing the cumulative sum of elements up to each index of the original
array. Once built, the sum of any contiguous range can be computed in
constant time instead of re-scanning the range every time.

## When to Use

- The array is static (no updates) or updates are rare and can be
  batched.
- Many range-sum queries need to be answered on the same array.
- A problem can be reframed in terms of comparing or counting partial
  sums (e.g. splitting an array into equal-sum parts).

## When NOT to Use

- The array is updated frequently between queries — rebuilding the
  prefix array after every update costs O(n), which erases the benefit.
  A Fenwick Tree or Segment Tree is a better fit in that case.
- Only a single range sum is ever needed — a plain loop is simpler and
  avoids the extra array.

## Pattern Recognition

- "Answer Q queries, each asking for the sum of a subarray."
- "Split the array into parts with equal sums."
- "Count subarrays/prefixes satisfying a sum-based condition."

---

## Intuition

Instead of recomputing a range sum from scratch every time, compute the
running total once while scanning the array, and store it at every
index. The sum of any range `[l, r]` is then just the difference between
two stored totals: everything up to `r`, minus everything up to `l - 1`.
This works because the overlapping part (from the start up to `l - 1`)
cancels out in the subtraction, leaving exactly the range in between.

## Prerequisites

- [DS005 - Arrays](../DS005-arrays/README.md) — needed for indexing and
  linear traversal, which the prefix array construction relies on
  directly.

---

## Complexity Analysis

- **Time:** O(n) to build the prefix array, O(1) per range-sum query.
- **Space:** O(n) for the prefix array.

---

## Implementation Walkthrough

The implementation uses a 1-indexed prefix array of size `n + 1`, with
`prefix[0] = 0` acting as padding. This removes the need for a special
case when a query's left bound is the very first element — the formula
works uniformly for every valid range.

```cpp
prefix[i + 1] = prefix[i] + arr[i];
// range sum of arr[l..r] (0-indexed, inclusive):
prefix[r + 1] - prefix[l];
```

The prefix array is declared as `long long` rather than `int`: even if
the input values fit in `int`, their cumulative sum can overflow it well
before the array ends. See `implementation.cpp` for the full, runnable
version with a sample input and expected output.

---

## Common Mistakes

**Implementation mistakes:**

- Using `int` instead of `long long` for the prefix array, causing
  silent overflow on large inputs.
- Sizing the prefix array as `n` instead of `n + 1`, leading to
  out-of-bounds access or an awkward special case for the first
  element.
- Mixing up the 0-indexed and 1-indexed range-sum formulas, causing an
  off-by-one error.
- Rebuilding the prefix array inside a query loop, which silently
  degrades the whole approach back to O(n) per query.

**Logical mistakes:**

- Assuming Prefix Sum still applies efficiently when the array is
  mutated between queries — it doesn't, without paying O(n) per update.
- Treating a query range as exclusive when the problem defines it as
  inclusive, or vice versa.

**Edge case(s):**

- Single-element ranges (`l == r`).
- A query covering the entire array.
- Arrays of size 0 or 1.

---

## Practice Problems

- [0012 - Number of Ways](../../../problems/codeforces/0000-0019/0012-number-of-ways/README.md) — Medium → Hard. Uses prefix sums together with a running count of upcoming target positions to count ways to split an array into three equal-sum parts.

---

## Related Algorithms

Prefix Sum is the foundation for several more advanced range-query
techniques covered later in the roadmap, including Prefix XOR,
Difference Array, and — for arrays that need to support updates —
Fenwick Tree and Segment Tree.

## Learning Path

Prefix Sum builds directly on Arrays (DS005) and is typically the first
range-query technique learned. It sets up the intuition needed for later
Data Structures topics that generalize the same idea to support updates
or other combining operations.
