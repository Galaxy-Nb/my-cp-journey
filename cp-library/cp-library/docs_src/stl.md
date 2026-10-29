---
title: STL for competitive programming
level: Newbie
summary: Every standard container and algorithm you will use, with complexities and the classic traps. The .cpp is a runnable demo.
file: stl_reference.cpp
---
## Part 1 — Using it (black box)

**In one line:** the containers and algorithms built into C++; knowing which one to pick (and its cost) is half of competitive programming.

### When to use it

All the time — most Div 2 A–C problems need nothing beyond the STL. The skill is matching the *question you keep asking* to the container that answers it cheaply:

| You keep asking… | Use | Cost |
|---|---|---|
| "element at index i", append at the end | `vector` | O(1) |
| add/remove at **both** ends | `deque` | O(1) |
| last-in-first-out (undo, DFS, brackets) | `stack` | O(1) |
| first-in-first-out (BFS, simulation) | `queue` | O(1) |
| "give me the largest / smallest so far", with inserts | `priority_queue` | O(log n) |
| "is x present?", sorted order, nearest value ≥ x | `set` (`multiset` if duplicates) | O(log n) |
| value attached to a key, keys sorted | `map` | O(log n) |
| value attached to a key, order irrelevant, speed matters | `unordered_map` (+ `SafeHash`) | O(1) avg |
| many bits, AND/OR/shift whole sets at once | `bitset<N>` | O(N/64) |
| sort, search in sorted data, permutations, sums | `<algorithm>` / `<numeric>` | see below |

### Interface

**Containers — the calls you will actually use**

| Container | Create | Core operations (time) |
|---|---|---|
| `vector<T>` | `vector<int> v(n, 0);` `vector<vector<int>> g(n, vector<int>(m));` | `push_back`, `pop_back`, `back`, `v[i]`, `size`, `resize`, `clear` — O(1); `insert`/`erase` in the middle O(n) |
| `deque<T>` | `deque<int> d;` | `push_front`, `push_back`, `pop_front`, `pop_back`, `front`, `back`, `d[i]` — O(1) |
| `stack<T>` / `queue<T>` | `stack<int> s;` `queue<int> q;` | `push`, `pop` (returns nothing!), `top` / `front`, `empty`, `size` — O(1) |
| `priority_queue<T>` | max-heap: `priority_queue<int> pq;` min-heap: `priority_queue<int, vector<int>, greater<int>> pq;` | `push`, `pop` O(log n); `top` O(1) |
| `set<T>` / `multiset<T>` | `set<int> s;` | `insert`, `erase(x)` (multiset: erases **all** copies), `erase(it)`, `count`, `find`, `s.lower_bound(x)` (first ≥ x), `s.upper_bound(x)` (first > x), `*s.begin()` (min), `*s.rbegin()` (max) — O(log n) |
| `map<K,V>` | `map<string,int> m;` | `m[k]` (creates k with 0 if missing), `count`, `find`, `erase`, `lower_bound`, loop `for (auto& [k, v] : m)` in key order — O(log n) |
| `unordered_map<K,V,SafeHash>` | `unordered_map<long long,int,SafeHash> m;` | same as map without ordering, O(1) average; call `m.reserve(n)` first for speed |
| `bitset<N>` | `bitset<1000> b;` (N is a compile-time constant) | `b[i]`, `set`, `reset`, `flip`, `count`, `&`, `|`, `^`, `<<`, `>>` — O(N/64) |
| `pair` / `tuple` / `array` | `pair<int,int> p = {1, 2};` `auto [a, b] = p;` | compare lexicographically (first, then second) |

**Algorithms** (`b, e` = `v.begin(), v.end()`)

| Call | Returns / does | Time |
|---|---|---|
| `sort(b, e)`, `sort(b, e, greater<>())`, `sort(b, e, cmp)` | sorts ascending / descending / custom | O(n log n) |
| `lower_bound(b, e, x)` | iterator to first element ≥ x (range must be sorted); index = `it - b` | O(log n) |
| `upper_bound(b, e, x)` | iterator to first element > x | O(log n) |
| `binary_search(b, e, x)` | `bool` present? | O(log n) |
| `v.erase(unique(b, e), e)` | removes duplicates (after sorting) | O(n) |
| `min_element / max_element(b, e)` | iterator to min / max | O(n) |
| `accumulate(b, e, 0LL)` | sum (the `0LL` sets the type!) | O(n) |
| `count(b, e, x)`, `count_if(b, e, pred)` | how many | O(n) |
| `reverse(b, e)`, `fill(b, e, x)`, `iota(b, e, 0)` | reverse / fill / 0,1,2,… | O(n) |
| `nth_element(b, b + k, e)` | puts the k-th smallest at index k | O(n) avg |
| `next_permutation(b, e)` | next arrangement; `do { } while (next_permutation(...))` visits all n! | O(n) |
| `gcd(a, b)`, `lcm(a, b)` | | O(log) |
| `__builtin_popcount(x)` / `popcountll` | number of set bits | O(1) |

### How to use it, step by step

1. Decide what question you ask repeatedly (table at the top) → pick the container.
2. Check the cost: with n = 2·10⁵ you can afford O(n log n) total, so every operation should be O(log n) or better.
3. Compile and run `stl_reference.cpp` once and read its output next to the code: every row above is demonstrated there.

### Worked example

*Problem:* process q commands: `add x`, `del x` (delete one copy of x), `ask x` (print the smallest number ≥ x, or −1), and finally print how many times each distinct number is left. A `multiset` answers "nearest ≥ x" and a `map` counts.

```example
int main() {
    int q;
    cin >> q;
    multiset<int> ms;
    while (q--) {
        string op;
        int x;
        cin >> op >> x;
        if (op == "add") ms.insert(x);
        else if (op == "del") { auto it = ms.find(x); if (it != ms.end()) ms.erase(it); }  // ONE copy
        else {
            auto it = ms.lower_bound(x);                 // member lower_bound: O(log n)
            cout << (it == ms.end() ? -1 : *it) << '\n';
        }
    }
    map<int, int> cnt;
    for (int x : ms) cnt[x]++;
    for (auto& [value, c] : cnt) cout << value << ':' << c << ' ';
    cout << '\n';
}
```

```input
7
add 5
add 5
add 9
ask 6
del 5
ask 1
ask 10
```

```output
9
5
-1
5:1 9:1
```

### Gotchas

1. `accumulate(b, e, 0)` sums in **int** and overflows — write `0LL`.
2. For `set`/`map` call the member `s.lower_bound(x)`; `std::lower_bound(s.begin(), s.end(), x)` is O(n).
3. `multiset::erase(x)` removes **every** copy; `ms.erase(ms.find(x))` removes one (check `find != end` first).
4. `m[k]` inserts k if missing — use `m.count(k)` / `m.find(k)` just to check.
5. Default `unordered_map` can be hacked into O(n) per operation on Codeforces; use `SafeHash` from the file.
6. A custom comparator must be strict (`<`, never `<=`), otherwise `sort` can crash.
7. Never `erase` from a container while looping over it with a range-for; use the iterator returned by `erase`.

## Part 2 — How it works inside

**vector.** Stores elements in one contiguous block with some spare *capacity*. When the block fills, it allocates a block twice as big and moves everything. Doubling means each element is moved only O(1) times on average, so `push_back` is "amortised O(1)". Contiguous memory is also why vectors are the fastest container for scanning: the CPU cache loves it.

**deque.** A list of fixed-size blocks plus an index of blocks, so both ends can grow without moving everything.

**priority_queue.** A *binary heap* inside a vector: element `i` has children `2i+1` and `2i+2`, and every parent is ≥ its children. `push` adds at the end and "bubbles up"; `pop` moves the last element to the root and "sinks it down". Each is one path of length log n.

**set / map / multiset.** A *red-black tree*: a binary search tree that recolours and rotates nodes after each change so its height stays ≤ 2·log n. Because it is a search tree, the elements are always in sorted order, which is what makes `lower_bound`, `begin()` (minimum) and `rbegin()` (maximum) cheap.

**unordered_map.** An array of *buckets*; a hash function maps the key to a bucket. If keys spread evenly, each bucket holds O(1) items. An attacker who knows the hash can send keys that all land in one bucket — `SafeHash` mixes the key with a random seed (splitmix64) so that's impossible.

**sort.** GCC uses *introsort*: quicksort, switching to heapsort if recursion gets too deep, and insertion sort for tiny pieces — guaranteed O(n log n).

**lower_bound.** Binary search: keep a range `[lo, hi)` whose answer lies inside, look at the middle, discard half. See the binary search guide.

**bitset.** Bits packed into 64-bit words, so an `&` of two bitsets of size N is only N/64 machine instructions. This "÷64" speed-up turns some O(n²) solutions into fast ones (see knapsack's `subset_sum`).

## Practice problems

- [CF 4C — Registration system](https://codeforces.com/problemset/problem/4/C) — `map<string,int>`.
- [CF 6E — Exposition](https://codeforces.com/problemset/problem/6/E) — `multiset` for a sliding window max − min.
- [CF 1520D — Same Differences](https://codeforces.com/problemset/problem/1520/D) — counting with `map` / sorting.
