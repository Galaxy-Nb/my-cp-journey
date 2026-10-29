---
title: Contest template (boilerplate)
level: Newbie
summary: The file you start every problem from. All library snippets are pasted into it.
---
## Part 1 — Using it (black box)

**In one line:** the `main.cpp` you start every single problem from; every other file in this library is pasted into it.

### When to use it

Always. In a contest you don't want to retype includes, fast-input lines and helper functions under time pressure, and you don't want each problem to start slightly differently. The template gives you one fixed, tested starting point:

- every standard header the library needs is already included, so **no snippet has its own `#include`**;
- input/output is already made fast;
- there is a `solve()` function that runs once per test case, which keeps variables of one test from leaking into the next (a very common Wrong Answer cause);
- a debug printer that is automatically switched off on the judge.

### Interface

| Name | What it is / does | Notes |
|---|---|---|
| `ll`, `ull`, `ld` | `long long`, `unsigned long long`, `long double` | use `ll` for anything that can exceed 2·10⁹ |
| `pii`, `pll` | `pair<int,int>`, `pair<ll,ll>` | |
| `chmin(a, b)` | sets `a = min(a, b)`; returns `true` if `a` changed | handy in DP: `if (chmin(dp[v], cand)) parent[v] = u;` |
| `chmax(a, b)` | sets `a = max(a, b)`; returns `true` if `a` changed | |
| `dbg(x, y, ...)` | prints `[x, y] = <x> <y>` to stderr | active only when compiled with `-DLOCAL`; on the judge it does nothing |
| `rng()` | random 64-bit number, seeded by the clock | for shuffling, random pivots, hashing bases |
| `solve()` | your solution for **one** test case | |
| `main()` | sets up fast I/O, reads `t`, calls `solve()` t times | delete `cin >> t;` for single-test problems |
| `PASTE LIBRARY SNIPPETS HERE` | the line where library code goes | paste in the order of their `Requires:` notes |

### How to use it, step by step

1. Copy `template.cpp` to a new file, e.g. `A.cpp`.
2. Read the problem. Does the input start with the number of test cases `t`? If **not**, delete the line `cin >> t;` (then `t` stays 1).
3. If you need library tools, open their `.cpp` files and paste them, one after another, at the `PASTE LIBRARY SNIPPETS HERE` line. If a file says `Requires: X`, paste `X` above it.
4. Write the logic for one test case inside `solve()`. Read with `cin >>`, print with `cout << ... << '\n'`.
5. Compile locally with debug on: `g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL A.cpp -o A && ./A < in.txt`.
6. Submit the same file unchanged (the judge doesn't define `LOCAL`, so `dbg` lines vanish).

### Worked example

*Problem:* t test cases; each gives n and an array of n numbers. Print the sum and the maximum.

```example
void solve() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    ll sum = 0, mx = LLONG_MIN;
    for (ll x : a) { sum += x; chmax(mx, x); }
    dbg(n, sum);                       // printed only with -DLOCAL
    cout << sum << ' ' << mx << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
}
```

```input
2
3
1 5 2
2
-7 1000000000000
```

```output
8 5
999999999993 1000000000000
```

### Gotchas

- After `ios::sync_with_stdio(false)`, never mix `cin` with `scanf` or `cout` with `printf`.
- Print `'\n'`, not `endl` — `endl` flushes output every time and can be 10× slower on big outputs. (Exception: interactive problems, where you *must* flush after each query.)
- Global arrays are zero-initialised once; if `solve()` uses globals, reset them yourself for each test case.

## Part 2 — How it works inside

**Why explicit includes instead of `bits/stdc++.h`?** `bits/stdc++.h` is a GCC-only header that includes *everything*. It works on Codeforces, but it is not standard, it slows compilation, and some judges (MSVC/Clang setups) don't have it. Listing the headers you need is portable and makes it obvious where each tool comes from.

**`ios::sync_with_stdio(false); cin.tie(nullptr);`** By default C++ streams stay synchronised with C's `printf/scanf` so you can mix them; that synchronisation costs time on every read. Turning it off lets `cin` buffer input in big blocks. `cin.tie(nullptr)` stops `cin` from flushing `cout` before every read — important for problems with many queries.

**The `dbg` macro.** `#__VA_ARGS__` turns the arguments into a string (so you see the variable *names*), and `dbg_all` prints the values. The `#ifdef LOCAL` guard means the macro becomes `0` on the judge, so a forgotten `dbg(...)` costs nothing.

**`chmin/chmax`.** Tiny helpers that remove a lot of repeated `if (x < best) best = x;` code, especially in DP. They return whether an update happened, which is handy when you also need to store a parent pointer.

**Random generator.** `mt19937_64` is a high-quality generator; seeding with the clock means each run differs, which defeats anti-hash or anti-randomised hacks.

**Multi-test pattern.** Most Codeforces problems start with `t`, the number of test cases. Putting each test into `solve()` keeps variables local, so nothing leaks from one test into the next — a very common source of Wrong Answer.

## Practice problems

- [CF 4A — Watermelon](https://codeforces.com/problemset/problem/4/A) — single test: delete `cin >> t;`.
- [CF 1352A — Sum of Round Numbers](https://codeforces.com/problemset/problem/1352/A) — the multi-test pattern.
- [CF 71A — Way Too Long Words](https://codeforces.com/problemset/problem/71/A) — string I/O inside `solve()`.
