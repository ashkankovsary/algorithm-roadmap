# DS015 - Prefix XOR

## Overview

Prefix XOR is a precomputation technique that mirrors Prefix Sum, but uses
the bitwise XOR operator instead of addition. Given an array, it builds an
auxiliary array that allows the XOR of any contiguous range to be computed
in O(1) time after an O(n) preprocessing step.

## When to Use

- The problem asks for the XOR of a range `[l, r]` of a static array,
  possibly across many queries.
- The problem describes a property that can be modeled with XOR, such as
  parity checks or detecting whether two ranges "cancel out."

## When NOT to Use

- The array is updated between queries (point or range updates) — a static
  prefix array cannot handle updates efficiently; a different data structure
  is needed for that.
- The problem needs range sums, minimums, maximums, or other non-XOR
  aggregates — use the aggregate-specific technique instead (e.g. Prefix
  Sum).

## Pattern Recognition

Look for problem statements that explicitly mention XOR of a subarray or
segment, or that describe a property naturally expressed through parity
(since XOR-ing a value with itself cancels it out).

---

## Intuition

The key property that makes Prefix XOR work is that XOR is its own inverse:
`x ^ x = 0` and `x ^ 0 = x`. This plays the same role that subtraction plays
in Prefix Sum, except the "undo" operation is XOR itself rather than a
different operator.

If `prefixXor[i]` is defined as the XOR of all elements before index `i`,
then the XOR of a range `[l, r]` is:

```
prefixXor[r + 1] ^ prefixXor[l]
```

Every element in `[0, l - 1]` appears in both `prefixXor[r + 1]` and
`prefixXor[l]`, so it gets XOR-ed with itself and cancels out, leaving only
the XOR of `arr[l..r]`.

## Prerequisites

- [DS010 - Prefix Sum](../DS010-prefix-sum/README.md) — Prefix XOR follows
  the same precomputation pattern; understanding why Prefix Sum works makes
  it straightforward to see why swapping the operator to XOR still works.

---

## Complexity Analysis

- **Time:** O(n) to build the prefix XOR array; O(1) per range query.
- **Space:** O(n) for the prefix XOR array.

---

## Implementation Walkthrough

See `implementation.cpp` for the full code.

The prefix XOR array is sized `n + 1`, with `prefixXor[0] = 0` representing
the XOR of an empty range — the same convention used in Prefix Sum. Range
queries then reduce to a single XOR between two precomputed values, using
the identity described in the Intuition section above.

---

## Common Mistakes

**Implementation mistakes:**

- Forgetting to size the prefix array as `n + 1`, causing out-of-bounds
  access when querying the last element.
- Using `+` or `|` instead of `^` when adapting code from Prefix Sum.

**Logical mistakes:**

- Assuming the range-XOR formula uses subtraction like Prefix Sum
  (`prefixXor[r] - prefixXor[l - 1]`). XOR's inverse is itself, not
  subtraction, so the correct formula is
  `prefixXor[r + 1] ^ prefixXor[l]`.
- Assuming XOR is monotonic the way sums of non-negative numbers are.
  Adding an element to a range can change the XOR unpredictably, including
  decreasing it, since XOR operates bit by bit rather than on numeric
  magnitude.

**Edge case(s):**

- Single-element ranges (`l == r`).
- A query over the entire array, which simplifies to `prefixXor[n]` since
  `prefixXor[0] = 0`.
- Empty input arrays (`n = 0`), which still require `prefixXor[0]` to exist.

---

## Practice Problems

- [0013 - AGAGA XOOORRR](../../../problems/codeforces/0000-0019/0013-agaga-xooorrr/README.md)

---

## Related Algorithms

- [DS010 - Prefix Sum](../DS010-prefix-sum/README.md)

## Learning Path

Prefix XOR builds directly on Prefix Sum and is itself a foundation for
later topics that combine prefix computations with other structures, such
as Hash Tables (for counting subarrays by their prefix XOR value) and Tries
(for maximizing subarray XOR).
