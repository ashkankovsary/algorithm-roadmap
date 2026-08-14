# DS005 - Arrays

## Overview

An array is the most fundamental data structure: a collection of elements
of the same type, stored contiguously in memory, where each element is
identified by a fixed index. Because the elements sit next to each other,
the address of any element can be computed directly from its index, which
makes reading or writing at a given position extremely fast and predictable.

## When to Use

- The number of elements is known in advance, or a reasonable upper bound
  exists.
- Most operations are reads or writes at a specific index, or appends at
  the end.
- Fast, predictable access to any element by position is important.
- The data will be traversed sequentially often, where memory locality
  matters for performance.

## When NOT to Use

- The workload involves frequent insertions or deletions in the middle or
  at the front of the collection — each such operation costs O(n) because
  later elements must shift.
- Elements need to be looked up by a key rather than a position (a hash
  table is a better fit).
- The size is highly unpredictable and grows/shrinks unpredictably in a way
  that causes frequent, costly reallocations.

## Pattern Recognition

Suspect an array-based approach when a problem:

- Talks about a fixed sequence of values (scores, weights, heights, etc.).
- Requires comparing or combining an element with its neighbors.
- Asks for counts, sums, or properties computed by scanning the sequence
  once or a small number of times.
- Provides input as "n values" that need to be read and processed in order.

---

## Intuition

An array's speed comes from two properties: contiguity and a direct address
formula. If an array starts at memory address `base` and each element takes
`s` bytes, the address of the element at index `i` is:

```
address(i) = base + i * s
```

This is a constant-time computation regardless of `i` or the array's size,
which is why indexed access is O(1). Contiguity also means that scanning an
array benefits from CPU cache prefetching, making linear traversal fast in
practice — not just in theory.

The tradeoff is that inserting or deleting an element anywhere except the
end requires shifting every subsequent element to preserve contiguity,
which costs O(n). This tradeoff — fast access, expensive restructuring — is
the lens through which arrays should be compared to structures introduced
later, such as stacks, queues, and linked structures.

## Prerequisites

- **F010 - C++ STL Essentials** — arrays in this repository are implemented
  using `std::vector`, so familiarity with its basic usage (declaration,
  appending, sizing, iteration) is required before this topic.

---

## Complexity Analysis

| Operation | Time | Space | Notes |
|---|---|---|---|
| Access by index | O(1) | O(1) | Direct address computation |
| Search (unsorted) | O(n) | O(1) | Must check elements one by one |
| Insert/Delete at end | O(1) amortized | O(1) | As long as capacity allows |
| Insert/Delete at middle/start | O(n) | O(1) | Requires shifting elements |
| Full traversal | O(n) | O(1) | One pass over all elements |
| Overall storage | — | O(n) | To hold n elements |

The O(1) amortized cost of appending comes from **amortized analysis**:
occasionally an append triggers a full reallocation and copy (O(n)), but
because this happens rarely (capacity typically doubles each time), the
average cost per append stays O(1) over a long sequence of operations.

---

## Implementation Walkthrough

The reference implementation (`implementation.cpp`) demonstrates five core
operations: indexed access, linear search, insertion at an index, deletion
at an index, and appending.

A few design choices are worth calling out:

- Functions that only read the array (`accessElement`, `linearSearch`)
  take it as `const vector<int>&` — passed by reference to avoid copying,
  but marked `const` so the function cannot modify the caller's data.
- Functions that modify the array (`insertAt`, `eraseAt`) take it as a
  plain reference, `vector<int>&`, since mutation is the whole point.
- Insertion and deletion use `arr.begin() + index` to convert an index
  into an iterator, since the standard library's `insert`/`erase`
  operate on iterators rather than raw positions.

See `implementation.cpp` for the full, runnable code.

---

## Common Mistakes

**Implementation mistakes:**

- Reading or writing outside the array's bounds (e.g. `arr[arr.size()]`).
  Unlike some languages, out-of-bounds access via `operator[]` does not
  throw — it is undefined behavior, which can silently corrupt data or
  crash unpredictably.
- Mixing signed and unsigned types when indexing (e.g. comparing a signed
  loop counter against an unsigned `size()`), which can cause subtle bugs
  in edge cases involving negative or boundary values.
- Forgetting that `insert`/`erase` invalidate existing iterators and
  indices at or after the affected position.

**Logical mistakes:**

- Assuming insertion or deletion in the middle of an array is O(1) — it is
  O(n), and repeated use inside a loop can easily cause a Time Limit
  Exceeded verdict.
- Performing repeated linear searches inside a loop, leading to an overall
  O(n²) solution, when the problem's constraints call for a faster
  approach.

**Edge case(s):**

- Empty arrays — traversal or search should handle a zero-length array
  gracefully rather than crashing.
- Operating exactly at the first or last index, where off-by-one errors
  are most likely.
- Arrays with a single element.

---

## Practice Problems

- [0011 - Block Adventure](../../../problems/codeforces/0000-0019/0011-block-adventure/README.md)

---

## Related Algorithms

Builds directly on:

- [F010 - C++ STL Essentials](../../fundamentals/F010-cpp-stl-essentials/README.md)

## Learning Path

Arrays are the first topic in the Data Structures category and the
foundation for nearly everything that follows in it — Prefix Sum, Stack,
Queue, Hash Tables, and beyond all build on the ideas introduced here.
