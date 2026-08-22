# DS025 - Stack

## Overview

A stack is a linear data structure that allows insertion and removal of
elements from only one end, called the top. It follows the **LIFO** (Last
In, First Out) principle: the most recently inserted element is always the
first one to be removed.

A stack supports four core operations:

- **push** — insert an element on top of the stack.
- **pop** — remove the element currently on top.
- **top / peek** — read the top element without removing it.
- **empty** — check whether the stack has any elements.

## When to Use

- The problem has a "most recent first" access pattern, where only the last
  unprocessed item matters at any point in time.
- The problem involves nested or hierarchical structures (parentheses,
  tags, nested function calls).
- You need to reverse the order of a sequence of operations or events.
- You are simulating recursion iteratively, or modeling a call stack.

## When NOT to Use

- You need access to arbitrary elements by position, not just the top —
  use an array instead.
- The required processing order is First In, First Out — use a Queue
  instead.
- You need to search or sort the stored elements frequently — a stack does
  not support efficient search.

## Pattern Recognition

- Matching or balancing symbols (parentheses, brackets, tags).
- Evaluating or converting arithmetic expressions (postfix, prefix).
- Undo / redo style operations.
- Finding the nearest previous element satisfying some condition (basis for
  Monotonic Stack).

---

## Intuition

Think of a stack of cards on a table: you can only add a card to the top,
and you can only take the top card off. To reach a card in the middle, you
first have to remove every card above it.

This restriction is exactly what makes push and pop fast — the structure
never needs to search for a position or shift other elements, because
there is only ever one valid place to add or remove: the top.

This behavior naturally matches problems where processing order must be
reversed relative to insertion order. A classic example is matching
brackets: a closing bracket can only ever close the **nearest** unmatched
opening bracket before it — never an earlier one. That "nearest unmatched"
requirement is precisely the LIFO rule a stack enforces.

## Prerequisites

- [DS005 - Arrays](../DS005-arrays/README.md) — a stack is commonly
  implemented on top of a dynamic array, using its end as the top of the
  stack.

---

## Complexity Analysis

| Operation | Time | Notes |
|---|---|---|
| push | O(1) amortized | Occasional reallocation when backed by a dynamic array, but amortized O(1) overall. |
| pop | O(1) | Removes the last element only. |
| top / peek | O(1) | Reads the last element only. |
| empty | O(1) | Reads the current size. |

- **Space:** O(n), where n is the number of elements currently stored in
  the stack.

---

## Implementation Walkthrough

See `implementation.cpp` for the full reference implementation. It
represents the stack as a `std::vector<int>` and exposes it through four
free functions: `stackPush`, `stackPop`, `stackTop`, and `stackEmpty`.

A couple of design choices worth noting:

- The vector is passed by reference to every function that needs to
  modify or read it, so no unnecessary copies of the underlying data are
  made.
- `stackTop` and `stackEmpty` take the vector as a `const` reference,
  since they only read from it and should never be able to modify it.
- `stackPop` and `stackTop` both assume the stack is non-empty; the
  caller is expected to check with `stackEmpty` first, since a stack
  interface itself has no well-defined behavior for popping or peeking an
  empty stack.

---

## Common Mistakes

**Implementation mistakes:**

- Calling `pop_back()` or `back()` on an empty stack. This is undefined
  behavior in C++ and can silently produce garbage results instead of a
  clear error — always check `stackEmpty` first.
- Forgetting to check the stack is non-empty before reading `top` inside a
  loop, for example when scanning a string for closing brackets.

**Logical mistakes:**

- Assuming any opening bracket matches any closing bracket, without
  checking that the *types* match (e.g. allowing `(` to close with `]`).
- Only checking for "no mismatch found" during a scan but forgetting to
  verify the stack is empty at the end — leftover unmatched opening
  brackets also make a sequence invalid.
- Using a stack where the required order is actually First In, First Out
  — that calls for a Queue, not a Stack.

**Edge case(s):**

- An empty input should typically be treated as valid/balanced, since the
  stack starts and ends empty.
- A sequence made entirely of opening brackets ends with a non-empty
  stack — invalid.
- A sequence made entirely of closing brackets fails on the very first
  character, since the stack is empty at that point — invalid.

---

## Practice Problems

- [0017 - Bracket Sequence](../../../problems/codeforces/0000-0019/0017-bracket-sequence/README.md)
- [0018 - Longest Regular Bracket Sequence](../../../problems/codeforces/0000-0019/0018-longest-regular-bracket-sequence/README.md)

---

## Related Algorithms

- DS030 - Monotonic Stack builds directly on this topic.
- F020 - Recursion relies on the same LIFO idea through the call stack.

## Learning Path

Previous topic: DS020 - Difference Array.
Next topic: DS030 - Monotonic Stack.
