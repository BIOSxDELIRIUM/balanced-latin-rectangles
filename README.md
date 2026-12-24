# Balanced Latin rectangles: exact minima and better upper bounds

[![verify](https://github.com/BIOSxDELIRIUM/balanced-latin-rectangles/actions/workflows/verify.yml/badge.svg)](https://github.com/BIOSxDELIRIUM/balanced-latin-rectangles/actions/workflows/verify.yml)

A follow-up to Zhengyu Li and Vijay Ganesh, *How Unbalanced Must a Latin Rectangle Be?*, [arXiv:2611.06003v1](https://arxiv.org/abs/2611.06003v1).

BIOS × Delirium Research Lab, December 2026.

In a k × n Latin rectangle let d(u, v) be the distance between the columns of symbols u and v, summed over the rows. The imbalance is I = Σ |d(u, v) − k(n+1)/3| over all pairs. Smaller is better. As in the literature, x.3 and x.6 stand for x + 1/3 and x + 2/3.

## Exact minima

Our branch and bound finds nothing below these values. The last column says whether a second program, the authors' own `code/bnb.c` split into 24 parts, agrees.

| size | minimum | nodes | time on 24 threads | second program |
|---|---|---|---|---|
| 2 × 14 | 268 | 1.53 · 10^8 | 3 s | yes, 7.26 · 10^10 nodes |
| 2 × 15 | 344⅔ | 2.11 · 10^9 | 46 s | yes, 1.10 · 10^12 nodes |
| 2 × 16 | 422 | 1.99 · 10^10 | 446 s | not run to the end |
| 3 × 10 | 80 | 9.07 · 10^7 | 3 s | yes, 4.34 · 10^11 nodes |
| 3 × 11 | 114 | 4.52 · 10^9 | 177 s | not run to the end |
| 4 × 9 | 53⅓ | 4.88 · 10^8 | 31 s | not run to the end |

Rectangles with these values are in the paper or in its references. The lower bounds are ours. They are computer-assisted and not formally verified. We searched arXiv, Zenodo, GitHub and the web on 22 December 2026 and found no earlier proof for these sizes.

## Better rectangles

We searched the 39 sizes with 9 ≤ n ≤ 13 and k ≥ 3, except 3 × 9, which the paper settles. For 19 sizes the imbalance is lower than every published value we know, on average 11.8 % lower. For 16 sizes we found the best published value again. For 8 × 13, 9 × 13, 11 × 13 and 12 × 13 our search stayed behind the rectangles of Ferudun.

| size | Li and Ganesh | Ferudun v1.2 | here |
|---|---|---|---|
| 7 × 9 | 43.3 | – | **40.6** |
| 8 × 9 | 42.6 | – | **42.0** |
| 6 × 10 | 60.0 | – | **56.0** |
| 7 × 10 | 58.0 | – | **56.0** |
| 8 × 10 | 58.6 | – | **50.6** |
| 9 × 10 | 64.0 | – | **52.0** |
| 6 × 11 | 88.0 | – | **82.0** |
| 7 × 11 | 84.0 | – | **76.0** |
| 8 × 11 | 78.0 | – | **68.0** |
| 9 × 11 | 84.0 | – | **72.0** |
| 10 × 11 | 100.0 | – | **72.0** |
| 5 × 12 | 140.0 | – | **138.6** |
| 6 × 12 | 120.0 | – | **108.0** |
| 7 × 12 | 121.3 | – | **114.6** |
| 8 × 12 | 116.6 | – | **102.6** |
| 9 × 12 | 106.0 | – | **72.0** |
| 10 × 12 | 124.0 | – | **94.6** |
| 11 × 12 | 136.6 | – | **113.3** |
| 10 × 13 | 154.6 | 132.6 | **130.0** |

A size in this table is an upper bound only. We do not claim that it is optimal. The full comparison is in `results.csv`.

## Check it

```
python3 check.py
```

reads the rectangles, computes the imbalance from the definition in exact fractions and compares it with `results.csv`. It needs nothing but Python. The files also pass `code/verify.py` of the [authors' repository](https://github.com/BrianLi009/Balanced-Latin-Rectangles) unchanged.

```
cc -O3 -march=native -DK=3 -DN=10 -o exact_3_10 exact/exact.c -lpthread
./exact_3_10 240 8
```

proves the value for 3 × 10: no rectangle has 3I < 240. With 242 instead of 240 the program finds one. The method is described at the top of `exact/exact.c`. The program agrees with plain enumeration for 11 small sizes and with known optima for 2 × 8 to 2 × 13, 3 × 8, 3 × 9, 4 × 8, 5 × 8 and 6 × 8. The logs are `exact/log.txt` and `exact/authors_solver_log.txt`.

To repeat the check with the authors' solver, take `code/bnb.c` from [their repository](https://github.com/BrianLi009/Balanced-Latin-Rectangles) (MIT licence) and apply our four added lines, `patch -p1 < exact/bnb_split.patch`. Then `./bnb 2 14 804 SECONDS 24 ID` searches part ID of 24, for ID from 0 to 23; "none below" in all 24 parts means that no rectangle has 3I < 804.

## Related work

- Z. Li and V. Ganesh, local search improving 33 upper bounds, 24 October 2026: [Zenodo 23624438](https://doi.org/10.5281/zenodo.23624438). These are the values of Table 1 of the paper and the baseline of the column *Li and Ganesh* above; we re-checked every size against this record, and none of our rectangles is worse than theirs.
- A. Ferudun, better rectangles with 13 columns, [version 1.2 of 15 December 2026](https://eulersolve.org/papers/latin-rectangles-13/), which covers 4 to 12 rows and is on the author's site only; [Zenodo 25110283](https://doi.org/10.5281/zenodo.25110283) is the older version 1.0. We recomputed all nine of his rectangles from the definition: for 4, 5, 6 and 7 rows we reached the same values, for 10 rows ours is lower, for 8, 9, 11 and 12 rows his is lower.
- W. Mitchell, all eight-column minima and the two-row limit: [Zenodo 25520640](https://doi.org/10.5281/zenodo.25520640).
- H. Ma and W. Zhang, how many rows a perfectly balanced rectangle needs: [Zenodo 24637833](https://doi.org/10.5281/zenodo.24637833).
- T. Valiyaparampil ([project-lemma](https://github.com/troytsv/project-lemma)) and M. Reaton ([lean-proofs](https://github.com/michaelreaton/lean-proofs/tree/main/latin-imbalance)), the growth of the minimum for a fixed number of rows.

## How it was made

The search programs, the proofs and the texts were written with the help of AI models (Claude, and as critics GPT and DeepSeek models). The checks above do not depend on them. If you find an error, please open an issue.
