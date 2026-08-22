# 0017 - Bracket Sequence

## Problem Information

- **Source:** Codeforces 223A
- **Rating:** 1700
- Given a string made of the characters `(`, `)`, `[`, and `]` (along with
  possibly other characters that are never part of a valid sequence), find
  a contiguous substring that forms a valid, correctly nested bracket
  sequence while containing as many `[` `]` pairs as possible. Output the
  number of `[` pairs it contains and the substring itself.

## Related Topics

- [DS025 - Stack](../../../../topics/data-structures/DS025-stack/README.md)

## Solution Idea

Scan the string once while keeping a stack of every character that has not
been matched yet. Whenever the current character matches the type on top
of the stack, it extends the length of the contiguous valid run currently
being built.

A run ends whenever a new unmatched opening bracket appears or an
unmatched closing bracket is found — at that point, the finished run is
recorded together with the index it ends at. If a later run turns out to
end exactly where an earlier recorded run starts, the two runs are
contiguous in the original string and get merged into a single, longer
run.

Any character that cannot be matched (a closing bracket with nothing to
match, or a mismatched type) is also pushed onto the stack, acting as a
"blocker": since it is never a valid opening bracket, no future run can
be merged across it.

Once the whole string has been scanned, the run with the highest number of
matched `[` `]` pairs is selected (breaking ties by choosing the longer
run), and its corresponding substring is reconstructed from its stored end
index and length.

## Complexity Analysis

- **Time:** O(n), each character is pushed and popped from the stack at
  most once.
- **Space:** O(n), for the stack and the list of completed runs.
