---
title: Monotonic stack & monotonic queue
level: Pupil
summary: Nearest smaller/greater element for every index, and sliding-window min/max — both in O(n).
---
## Part 1 — Using it (black box)

**In one line:** for every element, finds the nearest element to its left/right that is smaller (or greater) — and gives sliding-window minimums — all in O(n).

### When to use it

Two closely related tools.

**Monotonic stack (`previous_better`, `next_better`).** For each index i, "where is the closest j to the left (or right) whose value beats a[i]?" This is the key step in:

- *contribution technique*: "sum over all subarrays of their minimum" — a[i] is the minimum of every subarray that stays strictly between the previous smaller and the next smaller element;
- largest rectangle in a histogram (each bar extends until a smaller bar);
- "how many days until a warmer day" / stock span;
- DP transitions that jump to the nearest bigger element.

**Monotonic queue (`MonotonicQueue`, `sliding_window`).** A FIFO queue that can tell its minimum (or maximum) in O(1): sliding-window min/max, and DP like `dp[i] = min(dp[j]) + c` over the last k positions.

**Signals in the statement:** "nearest greater/smaller", "for every subarray… minimum/maximum", "window of length k", "visible", "next larger", n up to 10⁶.

### Interface

"Better" is defined by a comparator `better(x, y)` meaning *"x beats y"*:

| Comparator | `previous_better` finds the nearest… |
|---|---|
| `less<T>()` (default) | strictly smaller |
| `less_equal<T>()` | smaller or equal |
| `greater<T>()` | strictly greater |
| `greater_equal<T>()` | greater or equal |

| Call | Returns | Time |
|---|---|---|
| `previous_better(a, better)` | `vector<int> L`: `L[i]` = largest j < i with `better(a[j], a[i])`, or **−1** | O(n) |
| `next_better(a, better)` | `vector<int> R`: `R[i]` = smallest j > i with `better(a[j], a[i])`, or **n** | O(n) |
| `sliding_window(a, k, cmp)` | `vector<T>` of size n−k+1: `res[i]` = best of `a[i..i+k)`; `cmp = less` → minimum, `greater` → maximum | O(n) |
| `MonotonicQueue<T, Cmp> q;` | empty queue; default min, `MonotonicQueue<T, greater<T>>` for max | |
| `q.push(x)` / `q.pop()` | add at the back / remove the **oldest** element | O(1) amortised |
| `q.best()` | min (or max) of the elements currently in the queue (must be non-empty) | O(1) |
| `q.size()`, `q.empty()` | | O(1) |

### How to use it, step by step

1. Decide which neighbour you need (smaller/greater, strict or not, left/right) and pick the comparator from the table.
2. For counting "subarrays where a[i] is the minimum", combine `L = previous_better(a, less<>())` with `R = next_better(a, less_equal<>())` (strict on one side only, so equal values aren't counted twice). Then a[i] is the minimum of `(i − L[i]) · (R[i] − i)` subarrays.
3. For windows: `sliding_window(a, k)` directly, or a `MonotonicQueue` if the window size varies or you need it inside a DP.

### Worked example

*Problem:* print the sum of the minimums of **all** subarrays, then the minimum of every window of length k.

```example
// paste: monotonic_stack_queue
int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    auto L = previous_better(a, less<long long>());        // previous strictly smaller
    auto R = next_better(a, less_equal<long long>());      // next smaller-or-equal
    long long total = 0;
    for (int i = 0; i < n; i++) total += a[i] * (i - L[i]) * (R[i] - i);
    cout << total << '\n';
    for (long long m : sliding_window(a, k)) cout << m << ' ';
    cout << '\n';
}
```

```input
4 2
3 1 2 4
```

```output
17
1 1 2
```

(Subarray minimums: [3]=3, [1]=1, [2]=2, [4]=4, [3 1]=1, [1 2]=1, [2 4]=2, [3 1 2]=1, [1 2 4]=1, [3 1 2 4]=1 → 17.)

### Gotchas

- The index convention: −1 and n mean "none" — they make the counting formula work without special cases.
- Equal values: using strict comparison on both sides counts a subarray once per equal minimum (too many). Strict on one side, non-strict on the other.
- `q.pop()` removes the *oldest* pushed element, even if it is no longer stored internally — that's correct behaviour, not a bug.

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
