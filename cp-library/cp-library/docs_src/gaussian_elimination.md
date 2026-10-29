---
title: Gaussian elimination (linear systems)
level: Master
summary: Solve A·x = b with doubles, modulo a prime, or over GF(2) with bitsets; determinant and rank.
---
## Part 1 — Using it (black box)

**When to use.** n linear equations in m unknowns: probability/expected value systems (random walks), counting solutions mod p, XOR equation systems (light-switch puzzles), determinants (counting spanning trees — Kirchhoff's theorem).

```cpp
auto [status, x] = gauss<double>(A, b);       // or gauss<mint>(A, b) for exact mod-p
// status 0: no solution, 1: unique, 2: infinitely many (x = one solution, free vars = 0)
determinant(A);  rank_of(A);

// XOR system: row = m coefficient bits + bit m = right-hand side
vector<bitset<1001>> rows(n);
auto [st, xs] = gauss_xor(rows, m);
```

| Function | Time |
|---|---|
| `gauss`, `determinant`, `rank_of` | O(n · m · min(n, m)) |
| `gauss_xor` | O(n · m · min(n, m) / 64) |

> **Gotchas.** With doubles, the code uses partial pivoting (largest pivot) and EPS = 1e−9; badly conditioned systems may still lose precision — prefer modular arithmetic when the problem allows. For n ≈ 2000 over GF(2) the bitset version is essential.

## Part 2 — How it works inside

**Elimination = the school method, organised.** Go column by column. Find a row with a non-zero entry in this column (the *pivot*), swap it up, scale it so the pivot is 1, and subtract multiples of it from **every other** row to make the rest of the column 0. After processing all columns, each pivot column contains a single 1 (reduced row-echelon form), and the solution can be read off directly.

**Free variables & consistency.** A column without a pivot is a *free* variable (any value works → infinitely many solutions); we set it to 0. A row that became all zeros on the left but has a non-zero right-hand side reads "0 = c" → no solution. The code checks every equation at the end.

**Pivot choice.** For doubles, choosing the largest |value| keeps rounding errors from blowing up. For exact types (ModInt), any non-zero pivot works.

**Determinant.** Eliminate below the diagonal only; det = product of pivots, with a sign flip for each row swap.

**GF(2) with bitsets.** Over {0, 1}, "subtract a multiple" is just XOR. A `bitset` XORs 64 coefficients per machine instruction, so a 2000×2000 system takes ≈ 2000·2000·2000/64 = 1.25·10⁸ simple operations.

## Practice problems

- [CF 832E — Vasya and Shifts](https://codeforces.com/problemset/problem/832/E) — linear system mod 5, count solutions via rank.
- [CF 24D — Broken robot](https://codeforces.com/problemset/problem/24/D) — expected values; each row is a tridiagonal system.
- [CF 1155E — Guess the Root](https://codeforces.com/problemset/problem/1155/E) — interactive: query 11 points, solve for the coefficients mod p.
