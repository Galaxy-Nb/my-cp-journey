---
title: Matrix exponentiation
level: Expert
summary: Compute the n-th term of a linear recurrence (Fibonacci and friends) for n up to 10¹⁸ in O(k³ log n).
---
## Part 1 — Using it (black box)

**When to use.** A state of k numbers moves to the next state by a fixed *linear* rule, and you need the state after a huge number of steps: linear recurrences, counting paths of length n in a small graph, DP with a fixed transition applied 10¹⁸ times.

```cpp
using mint = ModInt<1000000007>;
Matrix<mint> M(2, 2);            // Fibonacci: [F(n+1), F(n)] = M * [F(n), F(n-1)]
M[0][0] = 1; M[0][1] = 1;
M[1][0] = 1;
mint fib_n = M.pow(n)[0][1];     // F(n)

Matrix<mint> A(k, k), B(k, k);
A * B;  A + B;  A * vec;  Matrix<mint>::identity(k);
```

| Operation | Time |
|---|---|
| `A * B` (k×k) | O(k³) |
| `pow(n)` | O(k³ log n) |

> **Gotcha.** k³ log n must be small: k = 100 and n = 10¹⁸ gives 6·10⁷ multiplications — fine; k = 300 is too slow. With `long long` entries, products overflow quickly; use ModInt.

## Part 2 — How it works inside

**Recurrence → matrix.** For aₙ = c₁aₙ₋₁ + c₂aₙ₋₂ + … + cₖaₙ₋ₖ, keep the vector of the last k terms. One step is a matrix: first row = coefficients, the rows below shift the vector down by one. So stateₙ = Mⁿ · state₀.

**Fast power.** Same binary exponentiation as for numbers: square M repeatedly and multiply the powers corresponding to the 1-bits of n — log n matrix multiplications. Works because matrix multiplication is associative.

**Paths in graphs.** If A is the adjacency matrix, (Aⁿ)[i][j] = number of walks of length n from i to j: multiplying sums over all intermediate vertices.

**Loop order i-k-j** keeps the innermost loop running along rows of both matrices (contiguous memory) — noticeably faster than i-j-k. Zero entries are skipped.

## Practice problems

- [CF 185A — Plant](https://codeforces.com/problemset/problem/185/A) — 2×2 matrix power.
- [CF 1182E — Product Oriented Recurrence](https://codeforces.com/problemset/problem/1182/E) — exponents follow a linear recurrence (mod p − 1).
- [CF 222E — Decoding Genome](https://codeforces.com/problemset/problem/222/E) — count strings with forbidden pairs: 52×52 matrix to the n.
