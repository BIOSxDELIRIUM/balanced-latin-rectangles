#!/usr/bin/env python3
"""Independent check of the rectangles in this folder. Standard library only: python3 check.py

A k x n array is a Latin rectangle if every row is a permutation of 1..n and no column repeats a symbol.
d(u, v) = sum over rows of |column of u - column of v|,   I = sum over pairs of |d(u, v) - k(n+1)/3|.
Everything is computed from this definition in exact fractions and compared with results.csv.
"""
import csv, pathlib, re, sys
from fractions import Fraction

HERE = pathlib.Path(__file__).resolve().parent


def value(text):
    """x.0, x.3, x.6 stand for x, x+1/3, x+2/3, as in the literature."""
    whole, part = text.split(".")
    return int(whole) + Fraction({"0": 0, "3": 1, "6": 2}[part], 3)


def imbalance(rows):
    k, n = len(rows), len(rows[0])
    for r in rows:
        if sorted(r) != list(range(1, n + 1)):
            raise ValueError("a row is not a permutation")
    for c in range(n):
        if len({r[c] for r in rows}) != k:
            raise ValueError("a column repeats a symbol")
    col = [{s: c for c, s in enumerate(r)} for r in rows]
    t = Fraction(k * (n + 1), 3)
    return sum(abs(sum(abs(p[u] - p[v]) for p in col) - t) for u in range(1, n + 1) for v in range(u + 1, n + 1))


def main():
    better = 0
    for row in csv.DictReader(open(HERE / "results.csv")):
        if row["status"] != "new":
            continue
        k, n = int(row["k"]), int(row["n"])
        text = (HERE / "rectangles" / f"k{k}_n{n}.txt").read_text()
        rows = [[int(x) for x in line.split()] for line in text.splitlines() if line.strip() and line[0] != "#"]
        if (len(rows), len(rows[0])) != (k, n):
            sys.exit(f"{k}x{n}: wrong size")
        published = [row[c] for c in ("Li_Ganesh_2611.06003v1", "Ferudun_v1.2_eulersolve") if row[c]]
        best = min(published, key=value)
        got, claimed, old = imbalance(rows), value(row["here"]), value(best)
        if got != claimed or not got < old:
            sys.exit(f"{k}x{n}: claimed {claimed}, computed {got}, earlier {old}")
        better += 1
        print(f"{k:2d} x {n:<2d}  {best:>6} -> {row['here']:>6}   -{float((old - got) / old) * 100:.1f} %")
    files = len(list((HERE / "rectangles").glob("k*_n*.txt")))
    if files != better:
        sys.exit(f"{files} files but {better} claims")
    print(f"OK: {better} rectangles are Latin, have the stated imbalance and improve every published value we know")


if __name__ == "__main__":
    main()
