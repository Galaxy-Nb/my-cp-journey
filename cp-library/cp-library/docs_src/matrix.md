---
title: Matrix exponentiation
level: Expert
summary: Compute the n-th term of a linear recurrence (Fibonacci and friends) for n up to 10¹⁸ in O(k³ log n).
---
## Part 1 — Using it (black box)

**In one line:** matrices with multiplication and fast powers — the tool for jumping a linear recurrence or a fixed transition **10¹⁸ steps ahead** in O(k³ log n).

### When to use it

If a state of k numbers becomes the next state by a fixed **linear** rule, then n steps are the n-th power of one k × k matrix, and powers are fast (log n multiplications):

- Fibonacci-like recurrences: F(n) = F(n−1) + F(n−2), aₙ = 2aₙ₋₁ + 3aₙ₋₃ + 5 (add a constant 1 to the state), …;
- number of **walks of length n** between two vertices of a small graph = entry of Aⁿ (A = adjacency matrix);
- count strings of length n (n up to 10¹⁸) avoiding forbidden letter pairs — states = last letter;
- a DP whose transition is the same at every step, with a huge number of steps and a small number of states.

**Signals in the statement:** n up to 10¹⁸, a recurrence or a transition with ≤ ~100 states, answer modulo a prime.

**Use something else when:** the number of states is big (k > ~200) → k³ log n is too slow; n is small → just loop.

### Interface

`T` is any type with `+`, `*`, `T(0)`, `T(1)` — usually `ModInt`.

| Call | Meaning | Time |
|---|---|---|
| `Matrix<T> M(n, m)` | n × m matrix of zeros | O(nm) |
| `Matrix<T> M(vector<vector<T>>{{…}, {…}})` | from nested vectors | |
| `Matrix<T>::identity(k)` | k × k identity | O(k²) |
| `M[i][j]` | read / write an entry | O(1) |
| `A * B` | matrix product (A is n × m, B is m × p) | O(n·m·p) |
| `A * v` | matrix times `vector<T>` | O(n·m) |
| `A + B` | entry-wise sum | O(n·m) |
| `M.pow(e)` | Mᵉ for a square M, e ≥ 0 (M⁰ = identity) | O(k³ log e) |

### How to use it, step by step

1. Write the state vector, e.g. `s = [F(n), F(n−1)]`.
2. Write the matrix M with `s_next = M · s` (one row per new state value).
3. Compute `M.pow(n)` and multiply by the initial state, or read the needed entry directly.

### Worked example

*Problem:* print F(10) and F(100) mod 10⁹+7, and the number of walks of length 3 from vertex 1 to vertex 4 and from 1 back to 1 in the graph with edges 1–2, 1–3, 2–3, 3–4.

```example
// paste: modint, matrix
int main() {
    using mint = ModInt<1000000007>;
    Matrix<mint> F(2, 2);
    F[0][0] = 1, F[0][1] = 1, F[1][0] = 1;     // [F(n+1), F(n)] = F * [F(n), F(n-1)]
    cout << F.pow(10)[0][1] << ' ' << F.pow(100)[0][1] << '\n';
    Matrix<mint> A(4, 4);
    for (auto [u, v] : vector<pair<int, int>>{{0, 1}, {0, 2}, {1, 2}, {2, 3}}) A[u][v] = A[v][u] = 1;
    Matrix<mint> A3 = A.pow(3);
    cout << A3[0][3] << ' ' << A3[0][0] << '\n';
}
```

```input
```

```output
55 687995182
1 2
```

(The only length-3 walk from 1 to 4 is 1 → 2 → 3 → 4; walks 1 → 2 → 3 → 1 and 1 → 3 → 2 → 1 return to 1.)

### Gotchas

- With plain `long long` entries, products overflow quickly — use `ModInt`.
- Cost is k³ per multiplication: k = 100, n = 10¹⁸ → 60 · 10⁶ ≈ 6·10⁷ operations (fine); k = 300 is 1.6·10⁹ (too slow).
- For several queries with different n, precompute M, M², M⁴, … once and multiply vectors (k² per step instead of k³).

## Part 2 — How it works inside

**Recurrence → matrix.** For aₙ = c₁aₙ₋₁ + c₂aₙ₋₂ + … + cₖaₙ₋ₖ, keep the vector of the last k terms. One step is a matrix: first row = coefficients, the rows below shift the vector down by one. So stateₙ = Mⁿ · state₀.

**Fast power.** Same binary exponentiation as for numbers: square M repeatedly and multiply the powers corresponding to the 1-bits of n — log n matrix multiplications. Works because matrix multiplication is associative.

**Paths in graphs.** If A is the adjacency matrix, (Aⁿ)[i][j] = number of walks of length n from i to j: multiplying sums over all intermediate vertices.

**Loop order i-k-j** keeps the innermost loop running along rows of both matrices (contiguous memory) — noticeably faster than i-j-k. Zero entries are skipped.

## Practice problems

- [CF 185A — Plant](https://codeforces.com/problemset/problem/185/A) — 2×2 matrix power.
- [CF 1182E — Product Oriented Recurrence](https://codeforces.com/problemset/problem/1182/E) — exponents follow a linear recurrence (mod p − 1).
- [CF 222E — Decoding Genome](https://codeforces.com/problemset/problem/222/E) — count strings with forbidden pairs: 52×52 matrix to the n.
