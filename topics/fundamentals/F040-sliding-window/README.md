# F040 - Sliding Window

## Overview

Sliding Window is a technique for efficiently processing contiguous
ranges (subarrays or substrings) of an array or string. Instead of
recomputing information from scratch for every possible range, a
"window" defined by two pointers is expanded and shrunk incrementally,
reusing the work already done for the previous window position.

## When to Use

- The problem asks about a **contiguous** subarray or substring, not
  an arbitrary subset.
- The relationship between the window's size and the condition being
  checked is **monotonic**: growing the window only ever pushes the
  condition in one direction (for example, a sum that only increases
  as more non-negative elements are added).
- The input size is large enough (e.g. 10⁵–10⁶) that a brute-force
  O(n²) scan over all start/end pairs would be too slow.

## When NOT to Use

- The array contains negative numbers and the condition is not
  monotonic under those values — growing or shrinking the window can
  then move the condition in either direction, breaking the core
  assumption that the left pointer never needs to move backward.
- The problem requires selecting a non-contiguous subset of elements.
- The condition depends on order-independent combinations that cannot
  be updated incrementally when one element enters or leaves the
  window.

## Pattern Recognition

Look for phrasing such as "contiguous", "subarray", "substring",
"longest", "shortest", or a fixed/bounded budget (sum, count, length)
that the window must respect. Problems asking for the smallest window
satisfying a condition, or the largest window that does not violate
one, are the two most common shapes.

---

## Intuition

Two pointers, `left` and `right`, both start at the beginning of the
sequence and always satisfy `left ≤ right`, together describing a
single contiguous range `[left, right]`.

The window is grown by advancing `right` one step at a time. Whenever
the window stops satisfying the required condition (or, symmetrically,
starts satisfying it — depending on whether the goal is a maximum or
minimum window), it is shrunk from the left by advancing `left`, until
the condition is restored.

This works because the relationship between window size and the
condition is monotonic: once a given `left` position has been checked
against the current `right` and found unsuitable, it will never become
suitable again without also moving `right`, so it never needs to be
revisited. That guarantee is exactly what allows the window to be
maintained incrementally, without recomputation from scratch.

## Prerequisites

- [F035 - Two Pointers](../F035-two-pointers/README.md) — Sliding
  Window is a specialization of the two-pointer pattern, where the two
  pointers move in the same direction and always bound a single
  contiguous range, rather than moving from opposite ends toward each
  other.

---

## Complexity Analysis

- **Time:** O(n) — the `right` pointer advances at most n times, and
  the `left` pointer, across the *entire* run of the algorithm (not
  per step of `right`), also advances at most n times. Summing all
  pointer movements gives O(n) total work, even though a naive glance
  at nested loops might suggest O(n²).
- **Space:** O(1) for the basic form (a running sum and two indices).
  Variants that track frequencies of elements within the window (e.g.
  counting distinct values) use O(k) space, where k is the number of
  distinct values that can appear — independent of the array length.

---

## Implementation Walkthrough

See `implementation.cpp` for two runnable variants: finding the
smallest window whose sum is at least a target, and the largest window
whose sum is at most a target. Both share the same skeleton — an outer
loop advancing `right`, and an inner loop adjusting `left` — but differ
in which loop construct is used to adjust `left`:

```cpp
while (currentSum >= target) {   // smallest window: keep shrinking
    best = min(best, right - left + 1);
    currentSum -= arr[left];
    left++;
}
```

The `while` (rather than `if`) is required whenever the goal is a
*minimum* window: after a single removal the condition may still hold,
and every further reduction of `left` must be checked before moving
`right` again. For a *maximum* window under an upper-bound condition,
a single shrink step per iteration of the outer loop is enough, since
the outer loop itself provides the repetition needed to keep shrinking
across successive values of `right`.

Both variants accumulate their running total incrementally — adding
`arr[right]` when the window grows and subtracting `arr[left]` when it
shrinks — rather than recomputing the sum from scratch, which is the
detail that keeps the algorithm at O(n).

---

## Common Mistakes

**Implementation mistakes:**

- Letting the running sum overflow `int` when the array is long or its
  values are large; accumulate into a wider type (e.g. `long long`)
  even if the individual elements are smaller.
- Using `if` instead of `while` when shrinking toward a *minimum*
  window — a single shrink step can leave the window smaller than
  necessary, and later opportunities to shrink further are missed.
- Recomputing the window's sum from scratch after moving a pointer,
  instead of adjusting it incrementally — this silently turns the
  algorithm back into O(n²).
- Using `right - left` instead of `right - left + 1` for the window's
  length, since both endpoints are inclusive.

**Logical mistakes:**

- Applying the technique to arrays containing negative numbers without
  adjusting the approach — the monotonicity the algorithm relies on no
  longer holds, and `left` may need to move backward, which the basic
  two-pointer form cannot do.
- Assuming any "contiguous range" problem qualifies without first
  checking that the condition is monotonic with respect to window
  size.
- Allowing `left` to advance past `right`, which can produce incorrect
  results or invalid indexing.

**Edge case(s):**

- An empty input array should be handled without special-casing —
  the outer loop simply never executes.
- No window may satisfy the condition at all; the result should be a
  clearly defined sentinel (e.g. 0), not a raw "infinity" value.
- A single element may already satisfy the condition on its own; the
  window must be able to shrink down to length 1.

---

## Practice Problems

- [0010 - The Best Vacation](../../../problems/codeforces/0000-0099/0010-the-best-vacation/README.md) —
  applies sliding window over a cyclically repeating array, combined
  with skipping full cycles in O(1) to stay within the time limit.

---

## Related Algorithms

- [F035 - Two Pointers](../F035-two-pointers/README.md) — the more
  general pattern that Sliding Window specializes.

## Learning Path

F040 is the final topic in the Fundamentals section. With Two Pointers
and Sliding Window in place, the roadmap moves on to the Data
Structures section, starting with `DS005 - Arrays`. Sliding Window
also resurfaces later in more advanced forms — for example, combined
with a monotonic deque to track a window's maximum or minimum
efficiently, or with prefix sums and binary search when the window
cannot be maintained by simple incremental updates alone.
