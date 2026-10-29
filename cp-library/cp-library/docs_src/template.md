---
title: Contest template (boilerplate)
level: Newbie
summary: The file you start every problem from. All library snippets are pasted into it.
---
## Part 1 — Using it (black box)

**What it is.** A ready `main.cpp`: all standard headers, short type names, a debug macro, a random generator, and a `solve()` that runs once per test case. Every snippet in this library is designed to be pasted at the line

```cpp
// ======================= PASTE LIBRARY SNIPPETS HERE =======================
```

**How to start a problem**

1. Copy `template.cpp` → `main.cpp`.
2. Paste any snippets you need at the marked line (if a snippet says `Requires: X`, paste `X` above it).
3. Write your logic inside `solve()`.
4. If the problem has only **one** test case, delete the line `cin >> t;`.

**What you get**

| Name | Meaning |
|---|---|
| `ll`, `ull`, `ld` | `long long`, `unsigned long long`, `long double` |
| `pii`, `pll` | pairs of ints / long longs |
| `chmin(a, b)` / `chmax(a, b)` | `a = min(a, b)` / `a = max(a, b)`, returns `true` if `a` changed |
| `dbg(x, y, ...)` | prints `[x, y] = 3 7` to stderr — **only** when compiled with `-DLOCAL`, so it never breaks a submission |
| `rng()` | 64-bit random number (seeded by time, so hackers cannot predict it) |

**Compile locally**

```bash
g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL main.cpp -o main && ./main < input.txt
```

> **Gotchas.** `ios::sync_with_stdio(false)` makes `cin/cout` fast, but after it you must **not** mix `cin` with `scanf` or `cout` with `printf`. Print newlines with `'\n'`, not `endl` (`endl` flushes the buffer every time and can be 10× slower).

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
