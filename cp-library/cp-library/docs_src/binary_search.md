---
title: Binary search on the answer
level: Newbie
summary: Find the boundary of a yes/no question that flips only once — in O(log range) checks.
---
## Part 1 — Using it (black box)

**In one line:** finds the exact point where a yes/no answer switches from "no" to "yes", asking only about log₂(range) questions.

### When to use it

Binary search is not only for "find x in a sorted array". Its real power is **binary search on the answer**: many problems ask for the *minimum* (or maximum) value of something, where computing it directly is hard, but *checking* a guess is easy.

The requirement is that the check is **monotone**: once it says yes, it says yes for every larger value. Picture the answers as `F F F F T T T T` and we want the first `T`.

**Signals in the statement:**

- "find the minimum possible maximum…" / "maximum possible minimum…"
- "minimum time / days / speed / capacity so that…"
- the answer can be huge (up to 10⁹ or 10¹⁸) but checking a candidate takes O(n)
- "the k-th smallest value of something" (check: are there ≥ k values ≤ x?)

**Use something else when:** the check isn't monotone (draw a few values first!) → maybe ternary search, or a direct formula; or you just need a position in a sorted vector → `lower_bound` from the STL.

### Interface

| Function | Parameters | Returns | Calls to `pred` |
|---|---|---|---|
| `first_true(lo, hi, pred)` | integers `lo < hi` (any integer type), `pred(x) -> bool` that is false…false, true…true on `[lo, hi)` | smallest x in `[lo, hi)` with `pred(x)` true; **`hi` if none** | ⌈log₂(hi − lo)⌉ |
| `last_true(lo, hi, pred)` | `pred` is true…true, false…false on `[lo, hi)` | largest x in `[lo, hi)` with `pred(x)` true; **`lo − 1` if none** | same |
| `first_true_real(lo, hi, pred, iterations = 100)` | doubles, `pred` false then true on `[lo, hi]` | the switch point, accuracy (hi − lo)/2¹⁰⁰ | `iterations` |

Total time = (number of calls) × (cost of one `pred`). With a 10¹⁸ range that's only 60 calls.

### How to use it, step by step

1. **Write the check** `ok(x)`: "is x good enough?" — e.g. "can we finish in x days?". Usually a greedy simulation in O(n).
2. **Confirm monotonicity:** if x works, does x+1 work too? If yes, you have F…F T…T and want `first_true`. If it's the reverse (good values are the small ones), use `last_true`.
3. **Choose the range** `[lo, hi)`: `lo` = smallest value that could ever be the answer, `hi` = one more than the largest. Make `hi` safely big, and make sure `ok` cannot overflow there (use `long long`, cap intermediate sums).
4. Call it and handle "no answer" (`hi` for `first_true`, `lo − 1` for `last_true`).

### Worked example

*Problem:* n books with page counts, k students. Each student reads a contiguous block of books. Minimise the largest number of pages any student reads.

*Check:* "can every student read at most x pages?" — greedily give books to a student until the next one doesn't fit; count students needed. If x works, any bigger x works → `first_true`.

```example
// paste: binary_search
int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> pages(n);
    for (auto& p : pages) cin >> p;
    auto ok = [&](long long x) {
        int students = 1;
        long long cur = 0;
        for (long long p : pages) {
            if (p > x) return false;               // a single book is too big
            if (cur + p > x) students++, cur = 0;  // start a new student
            cur += p;
        }
        return students <= k;
    };
    long long total = accumulate(pages.begin(), pages.end(), 0LL);
    cout << first_true(0LL, total + 1, ok) << '\n';
}
```

```input
4 2
12 34 67 90
```

```output
113
```

(12+34+67 = 113 for the first student, 90 for the second.)

### Gotchas

- `mid` is computed as `lo + (hi − lo) / 2`, so huge ranges don't overflow — but your `pred` must still be safe for every x in the range.
- If the predicate isn't monotone the answer is garbage, not an error. Print `ok(x)` for a few x to verify.
- Real numbers: always iterate a fixed number of times; `while (hi − lo > 1e-9)` can loop forever due to rounding.

## Part 2 — How it works inside

**The guessing game.** I think of a number between 1 and 100; you guess, I say "higher/lower". Asking the middle every time halves the possibilities, so after 7 questions only one number is left (2⁷ = 128 ≥ 100). Binary search is exactly this.

**Invariant.** We keep a half-open window `[lo, hi)` and promise: *the answer is somewhere in `[lo, hi]`* — everything left of `lo` is false, `hi` is true (or "no answer").

```
loop while lo < hi:
    mid = lo + (hi - lo) / 2        // written this way so lo + hi can't overflow
    if pred(mid): hi = mid          // mid is true -> answer is mid or to its left
    else:         lo = mid + 1      // mid is false -> answer is strictly right
```

Each step shrinks the window by about half and keeps the promise, so when `lo == hi` that point is the first true. `mid` is always `< hi`, so the window strictly shrinks — no infinite loops.

**Trace** with pred = (x ≥ 6) on [0, 10): (0,10) → mid 5 false → (6,10) → mid 8 true → (6,8) → mid 7 true → (6,7) → mid 6 true → (6,6). Answer 6 after 4 checks.

**`last_true`** is the same search on the opposite predicate: the last true is one before the first "not true".

**Why "binary search on the answer" is so powerful.** Many problems ask "what is the minimum X such that…". Checking a *given* X is often easy (greedy simulation), while computing X directly is hard. Binary search turns the hard question into log(range) easy ones.

## Practice problems

- [CF 1201C — Maximum Median](https://codeforces.com/problemset/problem/1201/C) — is median ≥ x reachable with k operations?
- [CF 760B — Frodo and pillows](https://codeforces.com/problemset/problem/760/B) — binary search Frodo's pillows.
- [CF 1613C — Poisoned Dagger](https://codeforces.com/problemset/problem/1613/C) — smallest k that deals enough damage.
