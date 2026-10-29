---
title: Monotonic stack & monotonic queue
level: Pupil
summary: Nearest smaller/greater element for every index, and sliding-window min/max — both in O(n).
---
## Part 1 — Using it (black box)

**When to use.**
- "For each i, the closest j to the left (or right) with a[j] < a[i]" → **monotonic stack**. Shows up in largest rectangle in a histogram, counting subarrays where a[i] is the minimum, stock span…
- "Minimum (or maximum) of every window of length k", or of a queue that you push/pop → **monotonic queue**.

```cpp
auto L = previous_better(a);                      // L[i] = last j < i with a[j] <  a[i], else -1
auto R = next_better(a);                          // R[i] = first j > i with a[j] <  a[i], else n
auto Lg = previous_better(a, greater<int>());     // previous strictly greater
auto Le = previous_better(a, less_equal<int>());  // previous smaller-or-equal
auto mins = sliding_window(a, k);                 // mins[i] = min of a[i..i+k)
auto maxs = sliding_window(a, k, greater<int>());

MonotonicQueue<long long> q;          // a FIFO queue that knows its minimum
q.push(x);  q.pop();  q.best();  q.size();
```

| Operation | Time |
|---|---|
| `previous_better`, `next_better`, `sliding_window` | O(n) total |
| `MonotonicQueue::push / pop / best` | O(1) amortised |

> **Gotcha (counting subarrays by minimum).** To count each subarray once when values repeat, use strict on one side and non-strict on the other: `previous_better(a, less<>())` with `next_better(a, less_equal<>())`. Then a[i] is the minimum of `(i − L[i]) · (R[i] − i)` subarrays.

## Part 2 — How it works inside

**Monotonic stack.** Walk left to right keeping a stack of indices whose values are increasing. When a new value `a[i]` arrives, pop every index whose value is **not** better than `a[i]`; those can never be the answer for anyone to the right, because `a[i]` is both closer and at least as good. Whatever remains on top is the nearest better element for `i`. Then push `i`.

Analogy: people standing in a line looking left; a tall person hides everyone shorter behind them, so you only need to remember the "visible" ones.

```
a = 3 1 4 1 5   (previous strictly smaller)
i=0: stack []      -> -1, push 0      stack [3]
i=1: pop 3 (3>=1)  -> -1, push 1      stack [1]
i=2: top 1 < 4     ->  1, push 2      stack [1,4]
i=3: pop 4, pop 1  -> -1, push 3      stack [1]
i=4: top 1 < 5     ->  3
```

Each index is pushed once and popped at most once → O(n) total even though there is a loop inside a loop.

**Monotonic queue.** Same idea at both ends of a deque. On `push(x)` we remove from the back every element not better than `x` (they are older *and* worse, so they can never be the minimum again). The front is always the best. `pop()` removes the oldest element: if that element is still at the front of the deque, drop it; otherwise it had already been thrown away earlier. We give every element an id (its push number) to tell these cases apart.

## Practice problems

- [CF 1407D — Discrete Centrifugal Jumps](https://codeforces.com/problemset/problem/1407/D) — DP transitions from monotonic stacks.
- [CF 547B — Mike and Feet](https://codeforces.com/problemset/problem/547/B) — for each a[i], the widest window where it is the minimum.
- [CF 1849E — Max to the Right of Min](https://codeforces.com/problemset/problem/1849/E) — two monotonic stacks while sweeping.
