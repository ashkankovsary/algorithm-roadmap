# DS020 - Difference Array

## Overview

A Difference Array is a technique that allows adding a value to every
element in a range in O(1), by storing only the differences between
consecutive elements instead of the elements themselves. After all
range updates are applied, a single prefix sum pass reconstructs the
final array in O(n).

## When to Use

- Many operations of the form "add `val` to every index in `[l, r]`"
  need to be applied.
- The final array only needs to be read **after** all updates are
  applied — not while updates are still being applied.

## When NOT to Use

- The array needs to be queried **between** updates (an online
  scenario). A Difference Array only supports offline reconstruction;
  for online range updates with online point/range queries, a Fenwick
  Tree or Segment Tree with lazy propagation is required instead.
- Only a handful of range updates are needed — the overhead of
  building and reconstructing the array isn't worth it for very small
  input sizes.

## Pattern Recognition

Look for problems that describe:

- Repeated range-add operations ("add `x` to positions `l` through
  `r`") applied many times.
- A final answer that only depends on the array's state after all
  updates have finished.

## Intuition

Instead of modifying every element in `[l, r]` directly, a Difference
Array modifies only two positions: `diff[l] += val` and
`diff[r + 1] -= val`. The value added at `l` "starts" the effect of
the update, and subtracting it at `r + 1` "cancels" that effect for
every index beyond `r`.

Taking a prefix sum of `diff` afterward reconstructs the actual array,
because each index accumulates every update that started at or before
it and hasn't been cancelled yet. This makes a Difference Array the
inverse operation of a Prefix Sum: a Prefix Sum turns an array into
cumulative sums, while a Difference Array turns an array into the
increments needed to rebuild it.

---

## Prerequisites

- [DS010 - Prefix Sum](../DS010-prefix-sum/README.md) — reconstructing
  the final array from a Difference Array is exactly a Prefix Sum pass,
  so this technique only makes sense once Prefix Sum is understood.

---

## Complexity Analysis

- **Time:** O(n + q), where `n` is the array size and `q` is the number
  of range updates — each update is O(1), and the final reconstruction
  is a single O(n) pass.
- **Space:** O(n) for the difference array itself.

---

## Implementation Walkthrough

See `implementation.cpp` for the full reference implementation. The
key design decisions:

- The difference array is allocated with size `n + 1` instead of `n`.
  This reserves a safe slot for `diff[r + 1]` even when an update's
  range extends to the last index (`r = n - 1`), avoiding an
  out-of-bounds write without needing a special case.
- The update function takes the difference array by reference, since
  it mutates it directly. The reconstruction function takes it by
  `const` reference, since it only reads from it and should never
  modify the caller's data.
- Building the difference array from an existing array and applying
  range updates are kept as separate functions, since a given problem
  may only need one of the two (e.g. starting from an all-zero array
  and only ever applying updates).

---

## Common Mistakes

**Implementation mistakes:**

- Forgetting the extra slot (`n + 1` instead of `n`) for the difference
  array, causing an out-of-bounds write when a range reaches the last
  index.
- Forgetting to reconstruct the array with a prefix sum pass at the
  end — the difference array itself is not the answer.
- Using `int` instead of `long long` when update values or their count
  are large enough to overflow during the prefix sum.
- Applying updates directly to the original array instead of the
  difference array, which defeats the entire purpose of the technique.

**Logical mistakes:**

- Trying to read a value in the middle of applying updates, before all
  updates are finished and the prefix sum has been taken — a
  Difference Array only supports offline, end-of-processing reads.
- Mixing up `diff[r] -= val` with `diff[r + 1] -= val` — the
  cancellation must happen one index *past* `r`, or the update's
  effect on index `r` itself gets cancelled too.

**Edge case(s):**

- A range update where `r` is the last valid index of the array.
- A single-index range update (`l == r`).
- A negative update value (decreasing a range instead of increasing
  it).
- An empty array.

---

## Practice Problems

- [0014 - Greg and Array](../../../problems/codeforces/0000-0019/0014-greg-and-array/README.md) — `*1400`, applies the Difference Array technique twice (once over operation indices, once over the array itself).
- [0015 - Karen and Coffee](../../../problems/codeforces/0000-0019/0015-karen-and-coffee/README.md) — `*1400`, a direct application combined with a second prefix sum for range-count queries.
- [0016 - Tea Tasting](../../../problems/codeforces/0000-0019/0016-tea-tasting/README.md) — `*1500`, combines Difference Array with Binary Search on Answer to find each range's boundary.

---

## Related Algorithms

- [DS010 - Prefix Sum](../DS010-prefix-sum/README.md) — the inverse
  operation; reconstructing a Difference Array is a Prefix Sum pass.
- [DS015 - Prefix XOR](../DS015-prefix-xor/README.md) — the same
  "opposite direction" relationship applies, with XOR replacing sum.

## Learning Path

Difference Array builds directly on Prefix Sum (DS010) and follows
Prefix XOR (DS015) in the roadmap, rounding out the set of array
techniques based on cumulative and inverse-cumulative transformations.
It leads into DS025 - Stack next, moving from array-based techniques
toward core linear data structures.
