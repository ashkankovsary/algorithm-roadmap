# 0013 - AGAGA XOOORRR

## Problem Information

- **Source:** Codeforces 1516B
- **Rating:** 1500

You are given an array. Repeatedly, two adjacent elements may be removed and
replaced by their XOR, shrinking the array by one each time. Determine
whether it is possible to stop at a length of 2 or more with all remaining
elements equal.

## Related Topics

- [DS015 - Prefix XOR](../../../../topics/data-structures/DS015-prefix-xor/README.md)

## Solution Idea

Repeatedly XOR-ing adjacent elements down to some final length is equivalent
to partitioning the original array into consecutive, non-empty pieces and
taking the XOR of each piece. Since the problem requires at least 2 elements
to remain, only 2-piece and 3-piece partitions need to be checked — it can be
shown that if a valid partition into 4 or more equal-XOR pieces exists, three
of those pieces can always be merged into one without breaking the equal-XOR
property, reducing it to a 3-piece (or fewer) case.

For any partition into `k` equal pieces, each with XOR value `v`, XOR-ing all
`k` pieces together reproduces the array's total XOR. Since `k` is 2 or 3
here (both odd or resulting in `v` after cancellation for k=2 specifically:
XOR-ing 2 copies of `v` gives 0, and 3 copies gives `v`), this fixes what `v`
must be in each case:

- **2 pieces:** possible exactly when the array's total XOR is 0 (then
  `piece1 == piece2` automatically).
- **3 pieces:** every piece must equal the array's total XOR, `v`. Using the
  prefix XOR array, this means we need a split point `i1` where
  `prefixXor[i1] == v` (end of piece 1), followed by a later split point
  `i2` where `prefixXor[i2] == 0` (end of piece 2, since
  `prefixXor[i2] ^ prefixXor[i1]` must equal `v`, and `prefixXor[i1]` is
  already `v`). Piece 3 is then automatically valid.

Both split points can be found with a single left-to-right scan of the
prefix XOR array, giving an O(n) solution per test case.

## Complexity Analysis

- **Time:** O(n) per test case — one pass to build the prefix XOR array, one
  pass to scan for the split points.
- **Space:** O(n) for the prefix XOR array.
