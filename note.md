# Exact minimum imbalance of Latin rectangles for 6 open sizes, and better bounds for 19 more

BIOS × Delirium Research Lab, December 2026

**Setting.** In a k × n Latin rectangle let c_i(u) be the column of symbol u in row i, d(u, v) = Σ_i |c_i(u) − c_i(v)| and I = Σ_{u<v} |d(u, v) − k(n+1)/3|. Let I_min(k, n) be the smallest I. Li and Ganesh ([arXiv:2611.06003](https://arxiv.org/abs/2611.06003)) give the best known values and prove I_min(3, 9) = 56.

**Theorem 1 (computer-assisted).** I_min(2, 14) = 268, I_min(2, 15) = 344⅔, I_min(2, 16) = 422, I_min(3, 10) = 80, I_min(3, 11) = 114, I_min(4, 9) = 53⅓.

**Theorem 2.** For the 19 sizes marked "new" in `results.csv`, I_min(k, n) is at most the value given there, which is lower than every published value we know. The rectangles are in `rectangles/`.

Theorem 2 is checked by `check.py`. The upper bounds in Theorem 1 are attained by published rectangles. The rest of this page explains the lower bounds.

**1. A family of identities.** Put e(u, v) = 3d(u, v) − k(n+1), an integer. In every row the distances over all pairs add up to (n−1)n(n+1)/6, so Σ e(u, v) = 0. Write e⁺ = max(e, 0) and e⁻ = max(−e, 0). Then Σ e⁺ = Σ e⁻ = 3I/2. Hence 3I is even, and for all a, b with a + b = 2

3I = Σ_{u<v} f(e(u, v)), where f(e) = a e⁺ + b e⁻.

**2. The bound.** Suppose the symbols in P are placed and those in U are not. For w in U let A(w) be a set of places that contains the place of w in every completion we still have to consider. For a, b ≥ 0

3I ≥ Σ_{u<v in P} f(e(u, v)) + Σ_{w in U} min_{x in A(w)} Σ_{u in P} f(e(u, x)) + C(|U|, 2) · m,

where m is the minimum of f(3d − k(n+1)) over k ≤ d ≤ k(n−1). This is the full range of d: in every row two different symbols are at least 1 and at most n − 1 columns apart. The three sums run over disjoint sets of pairs. The program uses seven pairs (a, b) at once. To exclude 3I < β with β even it drops a branch when some bound exceeds β − 2, and it removes x from A(w) when the bound with the cost of x in place of the minimum exceeds β − 2.

**3. Symmetry.** Permuting rows and reversing the order of the columns keep I. Together they act transitively on the 2k ends (row i, column 1) and (row i, column n). To each end belongs the symbol placed there and the sorted tuple of its other columns, reversed for column n. We may assume that the end (row 1, column 1) has the lexicographically smallest tuple, that the columns of its symbol increase from row 2 on, and that row 1 is the identity.

**4. Branching.** Every symbol has one place, and every cell (row, column) holds one symbol. The program branches on the symbol or the cell with the fewest candidates.

**5. Runs.** 24 threads of an AMD EPYC 7B13. The last column is a second program: the branch and bound of Li and Ganesh, with their pruning, split into 24 parts.

| size | minimum | nodes | time on 24 threads | second program |
|---|---|---|---|---|
| 2 × 14 | 268 | 1.53 · 10^8 | 3 s | yes, 7.26 · 10^10 nodes |
| 2 × 15 | 344⅔ | 2.11 · 10^9 | 46 s | yes, 1.10 · 10^12 nodes |
| 2 × 16 | 422 | 1.99 · 10^10 | 446 s | not run to the end |
| 3 × 10 | 80 | 9.07 · 10^7 | 3 s | yes, 4.34 · 10^11 nodes |
| 3 × 11 | 114 | 4.52 · 10^9 | 177 s | not run to the end |
| 4 × 9 | 53⅓ | 4.88 · 10^8 | 31 s | not run to the end |

For 2 × 9, 2 × 12, 2 × 14, 3 × 8, 3 × 9, 3 × 10, 4 × 8, 4 × 9 and 5 × 8 we also ran the program with β larger by 2, and it found a rectangle each time. For 3 × 9 it visits 2.9 · 10⁶ nodes; the published search needs 5.5 · 10⁹.

**6. How far to trust it.** The program agrees with plain enumeration of all rectangles for 11 sizes with n ≤ 7, and with the known minima for 2 × 8 to 2 × 13, 3 × 8, 3 × 9, 4 × 8, 5 × 8 and 6 × 8. For 2 × 14, 2 × 15, 3 × 10 the solver of Li and Ganesh reaches the same conclusion. The proof is not formalised and leaves no certificate that a smaller checker could read.

**Not claimed.** The values in Theorem 2 need not be optimal. Better rectangles with 13 columns and 4 to 12 rows were first published by A. Ferudun ([version 1.2](https://eulersolve.org/papers/latin-rectangles-13/), 15 December 2026, on the author's site only; [Zenodo 25110283](https://doi.org/10.5281/zenodo.25110283) holds the older version 1.0). We looked for earlier results in arXiv, Zenodo, GitHub and the web on 22 December 2026, and again on 23 December, when we recomputed every rectangle of version 1.2 from the definition; 12 × 13 was his, and our claim for that size was withdrawn. For the 19 sizes claimed here we found nothing earlier.
