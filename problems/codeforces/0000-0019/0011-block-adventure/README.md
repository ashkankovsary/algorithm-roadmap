# 0011 - Block Adventure

## Problem Information

- **Source:** Codeforces 1200B
- **Rating:** 1200

A character starts on top of the first column of a row of `n` columns, where
each column has a certain height (number of stacked blocks). The character
also carries a bag that starts with a given number of blocks and can hold an
unlimited amount. While standing on a column, the character may repeatedly
move one block between the column and the bag in either direction, changing
that column's height. The character can move to the next column only when
the height difference between the current and next column is within a given
limit. The task is to determine whether the character can reach the last
column.

## Related Topics

- [DS005 - Arrays](../../../../topics/data-structures/DS005-arrays/README.md)

## Solution Idea

Process the columns left to right, one gap at a time. For each gap between
column `i` and column `i + 1`:

- If the current column's height plus the allowed difference already covers
  the next column's height, the move is free. Any extra height beyond what's
  needed can be picked up as blocks and added to the bag — but never more
  blocks than the column actually has.
- Otherwise, check whether spending blocks from the bag (raising the current
  column) can close the remaining gap. If so, spend exactly that many blocks.
- If neither is possible, the character is stuck and the answer is "NO".

Since each column is only ever compared to its immediate neighbor, and the
bag's block count is just a running total updated as we go, the whole
problem reduces to a single left-to-right pass over the array — no need to
look back at earlier columns or reorder anything.

## Complexity Analysis

- **Time:** O(n) per test case — one pass over the columns.
- **Space:** O(n) — for storing the column heights.
