# 0010 - The Best Vacation

## Problem Information

- **Source:** Codeforces 1358D
- **Rating:** 1900

A year is made of `n` months, where the `i`-th month has `d_i` days,
and day `j` of any month is worth `j` "happiness points". You must
choose exactly `x` consecutive days to visit — not necessarily within
a single year, so the sequence of months repeats indefinitely — and
you want to maximize the total happiness earned over those `x` days.

## Related Topics

- [F040 - Sliding Window](../../../../topics/fundamentals/F040-sliding-window/README.md)

## Solution Idea

The array of month lengths repeats cyclically forever, so think of an
infinite sequence formed by repeating `a[0..n-1]`. A window of exactly
`x` consecutive days is a contiguous range in this infinite sequence,
and its score is the sum of triangular numbers of each maximal run of
days within it (day `j` of a run contributes `j`, so a full run of
length `L` contributes `1 + 2 + ... + L`).

This is a sliding window over the cyclic array: expand the window by
one day at a time and shrink it from the left whenever its length
exceeds `x`. Because the window always has length ≤ `x` after
shrinking, and the array is periodic, entire full cycles of the array
can be skipped in O(1) once it is known how many of them still fit
within the remaining budget — instead of advancing one day at a time,
the amount of days, sum, and score contributed by `k` full cycles can
be added directly using precomputed per-cycle totals.

When the window's length is smaller than `x`, the best answer is
simply the accumulated score. When the window's length would exceed
`x`, the extra part of the run that gets cut off must be handled
separately: only a prefix of that run's contribution should count,
which is found by subtracting the triangular sum of the exact overflow
from the total.

## Common Mistake Highlighted

Two notable issues came up while solving this:

- The triangular-number helper was first written using `float`
  arithmetic (`((float)(a + 1) / 2) * a`), which risks precision loss
  for large values. It should be computed purely with integer
  arithmetic: `(a + 1) * a / 2`.
- When skipping full cycles to avoid a TLE, it is not enough to scale
  the running sum and score by the number of skipped cycles — the
  pointer tracking the absolute day count must also be advanced by the
  same number of cycles, or the loop never actually terminates faster.
  Additionally, once the window can span more than one cycle, both
  pointers must be indexed into the array with `% n`, since they now
  represent absolute day counts rather than array indices.

## Complexity Analysis

- **Time:** O(n) — both pointers advance a bounded number of times
  overall, and skipping full cycles is done in O(1) per skip rather
  than one day at a time.
- **Space:** O(n) — to store the input array.
