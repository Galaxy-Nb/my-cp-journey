---
title: STL for competitive programming
level: Newbie
summary: Every standard container and algorithm you will use, with complexities and the classic traps. The .cpp is a runnable demo.
file: stl_reference.cpp
---
## Part 1 — Using it (black box)

The STL (Standard Template Library) is the toolbox that ships with C++. `stl_reference.cpp` is a **runnable** tour: compile it and read the output side by side with the code.

### Containers

| Container | Think of it as | Key operations | Time |
|---|---|---|---|
| `vector<T>` | resizable array | `push_back`, `pop_back`, `v[i]`, `size` | O(1) (amortised) |
| `deque<T>` | array open at both ends | `push_front/back`, `pop_front/back`, `d[i]` | O(1) |
| `stack<T>` / `queue<T>` | plate pile / waiting line | `push`, `pop`, `top` / `front` | O(1) |
| `priority_queue<T>` | "always give me the biggest" | `push`, `pop`, `top` | O(log n), top O(1) |
| `set<T>` | sorted, no duplicates | `insert`, `erase`, `count`, `lower_bound` | O(log n) |
| `multiset<T>` | sorted, duplicates allowed | same as set | O(log n) |
| `map<K,V>` | sorted dictionary | `m[k]`, `find`, `erase`, `lower_bound` | O(log n) |
| `unordered_map/set` | hash table | same, no ordering | O(1) average |
| `bitset<N>` | N bits packed 64 per word | `&,|,^,<<,>>`, `count`, `test` | O(N/64) |
| `list<T>` | linked list | insert/erase at an iterator | O(1) |
| `pair`, `tuple`, `array` | small fixed records | compare lexicographically | — |

### Algorithms (`<algorithm>`, `<numeric>`)

| Call | Does | Time |
|---|---|---|
| `sort(b, e)` / `sort(b, e, cmp)` | sort | O(n log n) |
| `stable_sort` | sort, equal elements keep order | O(n log n) |
| `lower_bound / upper_bound` | first `≥ x` / first `> x` in a **sorted** range | O(log n) |
| `binary_search`, `equal_range` | membership / all copies of x | O(log n) |
| `unique` (+ `erase`) | remove adjacent duplicates | O(n) |
| `nth_element` | put the k-th smallest at position k | O(n) average |
| `min_element / max_element / accumulate / count_if` | scans | O(n) |
| `next_permutation` | next arrangement (loop for all n!) | O(n) |
| `reverse, rotate, fill, iota, partial_sum` | array utilities | O(n) |
| `gcd, lcm` (C++17) | number theory | O(log) |
| `__builtin_popcount / clz / ctz` (GCC) | count / leading / trailing bits | O(1) |

> **The five classic traps**
> 1. `accumulate(v.begin(), v.end(), 0)` sums in **int** and overflows. Write `0LL`.
> 2. For a `set`, call `s.lower_bound(x)`, **not** `lower_bound(s.begin(), s.end(), x)` — the second is O(n).
> 3. `multiset::erase(x)` deletes **all** copies. To delete one: `ms.erase(ms.find(x))`.
> 4. `map[k]` **creates** `k` if missing. Use `count` or `find` just to check.
> 5. `unordered_map` with default hashing can be hacked on Codeforces (forced collisions → O(n) per operation). Use the `SafeHash` from the file.
>
> Also: a custom comparator must be **strict** (`<`, never `<=`), or `sort` can crash.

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
