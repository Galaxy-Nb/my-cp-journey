---
title: Gaussian elimination (linear systems)
level: Master
summary: Solve A·x = b with doubles, modulo a prime, or over GF(2) with bitsets; determinant and rank.
---
## Part 1 — Using it (black box)

**In one line:** solves systems of linear equations A·x = b — with real numbers, modulo a prime, or over XOR (bits) — and computes determinants and ranks.

### When to use it

Whenever the unknowns are tied together by **linear** equations:

- **expected values / probabilities** in random processes: E[state] = 1 + Σ p · E[next state] gives one equation per state (random walks, games with cycles);
- counting solutions of a system **mod p** (the number is p^(free variables) if consistent);
- **XOR systems**: "pressing a button toggles some lights; can all lights be turned off?" — each light is an equation over GF(2);
- recovering a polynomial's coefficients from values (interpolation as a linear system);
- determinant (e.g. number of spanning trees via Kirchhoff's theorem).

**Signals in the statement:** n ≤ 100–500 unknowns (n³ must fit), "each state's expectation depends on others", "toggle", "modulo a small prime", "system of equations".

**Use something else when:** the system is a chain/tree (often solvable directly or by DP); n is large and sparse (special structure needed).

### Interface

`A` is `vector<vector<T>>` (n equations × m unknowns), `b` is `vector<T>` (n values). `T` = `double` / `long double` (pivoting, EPS = 1e−9) or `ModInt` (exact).

| Call | Returns | Time |
|---|---|---|
| `auto [status, x] = gauss<T>(A, b)` | `status` 0 = no solution, 1 = unique, 2 = infinitely many; `x` = one solution (free variables set to 0) | O(n·m·min(n, m)) |
| `determinant<T>(A)` | det of a square matrix | O(n³) |
| `rank_of<T>(A)` | rank (exact types recommended) | O(n·m·min(n, m)) |
| `auto [status, x] = gauss_xor<MAXB>(rows, m)` | XOR system: each row is a `bitset<MAXB>` with coefficient bits 0..m−1 and the right-hand side in bit m (MAXB > m); `x` is a `bitset` | O(n·m·min(n,m)/64) |

### How to use it, step by step

1. Number the unknowns 0..m−1 and write one row per equation: coefficients in `A[i]`, constant in `b[i]` (move everything with unknowns to the left).
2. Choose `T`: answers asked mod p → `ModInt<p>`; real answers → `double`/`long double`; on/off puzzles → `gauss_xor`.
3. Call and check `status` before using `x`.

### Worked example

*Problem:* solve 2x + y − z = 8, −3x − y + 2z = −11, −2x + y + 2z = −3 with doubles; print its determinant; then solve the lights puzzle "button 0 toggles lights 0, 1; button 1 toggles lights 1, 2; button 2 toggles light 2 — lights 0 and 2 are on, light 1 is off".

```example
// paste: gaussian_elimination
int main() {
    vector<vector<double>> A = {{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}};
    vector<double> b = {8, -11, -3};
    auto [status, x] = gauss(A, b);
    cout << status << fixed << setprecision(3);
    for (double v : x) cout << ' ' << v;
    cout << '\n' << determinant(A) << '\n';
    // XOR system: unknown j = "press button j"; row i = light i; bit 3 = light is on (must be toggled odd times)
    vector<bitset<8>> rows(3);
    rows[0][0] = 1;                    rows[0][3] = 1;   // light 0: button 0           , on
    rows[1][0] = 1; rows[1][1] = 1;    rows[1][3] = 0;   // light 1: buttons 0 and 1    , off
    rows[2][1] = 1; rows[2][2] = 1;    rows[2][3] = 1;   // light 2: buttons 1 and 2    , on
    auto [st, press] = gauss_xor(rows, 3);
    cout << st << ' ' << press[0] << press[1] << press[2] << '\n';
}
```

```input
```

```output
1 2.000 3.000 -1.000
-1.000
1 110
```

(Press buttons 0 and 1: light 0 toggles once, light 1 twice, light 2 once — exactly the lights that were on.)

### Gotchas

- Floating point: answers are approximate; print with enough digits and never compare with `==`.
- Status 2 returns *one* solution; the number of solutions mod p is p^(m − rank).
- `gauss_xor`'s `MAXB` is a compile-time constant (`bitset` size): it must be > m.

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
