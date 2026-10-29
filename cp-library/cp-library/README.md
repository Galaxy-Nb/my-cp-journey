# CP Library — paste-ready C++ for competitive programming

70 topics, from Newbie to LGM. Every topic = **one paste-ready `.cpp` snippet** + **one HTML guide** next to it.
Open `index.html` in a browser for the full illustrated catalogue.

## How to use (30 seconds)

1. Copy `00_setup/template/template.cpp` → `main.cpp`.
2. Paste the snippets you need at the line `// ===== PASTE LIBRARY SNIPPETS HERE =====`.
   A few snippets say `Requires: X` at the top (e.g. Kruskal needs DSU) — paste `X` above them.
3. Write `solve()`. Submit. Snippets contain no `#include`, no `#pragma once`, no `using namespace std` —
   they rely only on the template's includes, so they never clash with each other or with your code.

Exception: `ordered_set.cpp` keeps its two GNU `pb_ds` includes, because those aren't standard headers.

## Each guide has the same structure

**Part 1 — black box** (everything you need to *use* it, without knowing how it works):

- *In one line* — what it does.
- *When to use it* — the kinds of problems it solves, the **signals in a problem statement** that point to it, and when to use something else instead.
- *Interface* — a table of every constructor/function/field: parameters, what it returns, preconditions, time complexity.
- *How to use it, step by step* — the recipe, including index conventions and the usual setup.
- *Worked example* — a complete small problem with code, input and expected output. Every one of the 70 examples is compiled and run by `tools/run_tests.sh`, so they are guaranteed to work.
- *Gotchas* — the mistakes people actually make with it.

**Part 2 — inside the box:** how and why it works, step by step, with small traces and pictures.

**Practice:** 3 problems (Codeforces; CSES where Codeforces has no clean example), plus the full code with a copy button.

## Conventions (same everywhere)

| Thing | Convention |
|---|---|
| Indices | 0-based |
| Ranges | half-open `[l, r)` — "elements 2..5 inclusive" is `(2, 6)` |
| Unweighted graph | `vector<vector<int>> adj` |
| Weighted graph | `vector<vector<pair<int, W>>> adj` with `(to, weight)` |
| Types | templates: `Fenwick<long long>`, `SegTree(n, e, op)` with lambdas, `ModInt<998244353>`… |
| Recursion | avoided wherever depth could reach n (iterative DFS/BFS), so 10⁶-vertex chains are safe |
| Standard | C++17 (GCC). `__int128` and `__builtin_*` are used where they help |

## Verified

`bash tools/run_tests.sh` does three things:

1. pastes **each** snippet alone under the template (plus its `Requires`) and compiles with `-Wall -Wextra -Wshadow`;
2. pastes **all 68 snippets together** under the template (proving they're compatible) and runs
   `tests/stress_tests.cpp` — ~460,000 randomized checks against brute-force solutions, with AddressSanitizer and UBSan;
3. checks fast I/O on real input and runs the template and the STL demo;
4. compiles and runs **every worked example** from the guides and compares it with the expected output (`tools/check_examples.py`).

Last run: all snippets compile alone and together, **460,384 checks, 0 failures, 70/70 worked examples correct**.

Rebuild the guides after editing anything in `docs_src/`: `python3 tools/build_docs.py` (needs `pip install markdown`).

## Repository layout

```
cp-library/
├── index.html                  catalogue of every guide
├── 00_setup/                   template.cpp, fast_io.cpp, stl_reference.cpp (runnable STL tour)
├── 01_basics/                  binary/ternary search, prefix sums, two pointers, compression, merge sort, bits
├── 02_data_structures/         DSU (+rollback), Fenwick, sparse table, segment trees (plain/lazy/persistent),
│                               Li Chao, ordered set, tries, treap, Mo, monotonic stack/queue
├── 03_trees/                   Euler tour, LCA, HLD, centroid decomposition, DSU on tree, rerooting, link-cut tree
├── 04_graphs/                  BFS/DFS, Dijkstra, Bellman-Ford, Floyd, topo sort, SCC, bridges, MST,
│                               Dinic, min-cost flow, Hopcroft-Karp, 2-SAT, Euler path
├── 05_math/                    ModInt, combinatorics, number theory, sieve, Pollard rho, matrix, FFT/NTT,
│                               FWHT, XOR basis, Gaussian elimination
├── 06_strings/                 hashing, KMP, Z, Manacher, Aho-Corasick, suffix array, suffix automaton, eertree
├── 07_dp/                      LIS, knapsack, digit DP, bitmask DP, SOS DP, DP optimizations (D&C, Knuth, CHT, Aliens)
├── 08_geometry/                points/segments/polygons, convex hull
├── docs_src/                   Markdown sources of the guides
├── tests/stress_tests.cpp      randomized brute-force tests
└── tools/                      run_tests.sh, build_docs.py
```

Each topic folder looks like `02_data_structures/fenwick/{fenwick.cpp, fenwick.html}`.

## Suggested learning path

Newbie → Pupil: template, STL, binary search, prefix sums, two pointers, BFS/DFS, DSU, Dijkstra, sieve, ModInt, LIS, knapsack.
Specialist → Expert: Fenwick, segment tree, sparse table, LCA, Euler tour, topo sort, SCC, bridges, hashing, KMP/Z, combinatorics, bitmask & digit DP.
Candidate Master → Master: lazy/persistent segment trees, HLD, DSU on tree, Mo, 2-SAT, flows, matching, Aho-Corasick, suffix array, FFT, SOS DP, XOR basis.
Grandmaster → LGM: centroid decomposition, link-cut tree, suffix automaton, eertree, Pollard rho, FWHT, DP optimizations.

## All topics

### Setup

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Contest template (boilerplate) | Newbie | [`template.cpp`](00_setup/template/template.cpp) | [guide](00_setup/template/template.html) |
| STL for competitive programming | Newbie | [`stl_reference.cpp`](00_setup/stl/stl_reference.cpp) | [guide](00_setup/stl/stl.html) |
| Fast I/O | Pupil | [`fast_io.cpp`](00_setup/fast_io/fast_io.cpp) | [guide](00_setup/fast_io/fast_io.html) |

### Basics

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Binary search on the answer | Newbie | [`binary_search.cpp`](01_basics/binary_search/binary_search.cpp) | [guide](01_basics/binary_search/binary_search.html) |
| Prefix sums & difference arrays | Newbie | [`prefix_sums.cpp`](01_basics/prefix_sums/prefix_sums.cpp) | [guide](01_basics/prefix_sums/prefix_sums.html) |
| Bit manipulation | Pupil | [`bit_manipulation.cpp`](01_basics/bit_manipulation/bit_manipulation.cpp) | [guide](01_basics/bit_manipulation/bit_manipulation.html) |
| Coordinate compression | Pupil | [`coordinate_compression.cpp`](01_basics/coordinate_compression/coordinate_compression.cpp) | [guide](01_basics/coordinate_compression/coordinate_compression.html) |
| Merge sort & counting inversions | Pupil | [`merge_sort.cpp`](01_basics/merge_sort/merge_sort.cpp) | [guide](01_basics/merge_sort/merge_sort.html) |
| Two pointers (sliding window) | Pupil | [`two_pointers.cpp`](01_basics/two_pointers/two_pointers.cpp) | [guide](01_basics/two_pointers/two_pointers.html) |
| Ternary search | Specialist | [`ternary_search.cpp`](01_basics/ternary_search/ternary_search.cpp) | [guide](01_basics/ternary_search/ternary_search.html) |

### Data structures

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Disjoint Set Union (Union-Find) | Pupil | [`dsu.cpp`](02_data_structures/dsu/dsu.cpp) | [guide](02_data_structures/dsu/dsu.html) |
| Monotonic stack & monotonic queue | Pupil | [`monotonic_stack_queue.cpp`](02_data_structures/monotonic_stack_queue/monotonic_stack_queue.cpp) | [guide](02_data_structures/monotonic_stack_queue/monotonic_stack_queue.html) |
| Fenwick tree (Binary Indexed Tree) | Specialist | [`fenwick.cpp`](02_data_structures/fenwick/fenwick.cpp) | [guide](02_data_structures/fenwick/fenwick.html) |
| Ordered set (order statistics tree) | Specialist | [`ordered_set.cpp`](02_data_structures/ordered_set/ordered_set.cpp) | [guide](02_data_structures/ordered_set/ordered_set.html) |
| Segment tree (point update, range query) | Specialist | [`segment_tree.cpp`](02_data_structures/segment_tree/segment_tree.cpp) | [guide](02_data_structures/segment_tree/segment_tree.html) |
| Sparse table | Specialist | [`sparse_table.cpp`](02_data_structures/sparse_table/sparse_table.cpp) | [guide](02_data_structures/sparse_table/sparse_table.html) |
| Trie (prefix tree) | Specialist | [`trie.cpp`](02_data_structures/trie/trie.cpp) | [guide](02_data_structures/trie/trie.html) |
| Binary trie (XOR trie) | Expert | [`binary_trie.cpp`](02_data_structures/binary_trie/binary_trie.cpp) | [guide](02_data_structures/binary_trie/binary_trie.html) |
| Lazy segment tree (range update, range query) | Expert | [`lazy_segment_tree.cpp`](02_data_structures/lazy_segment_tree/lazy_segment_tree.cpp) | [guide](02_data_structures/lazy_segment_tree/lazy_segment_tree.html) |
| DSU with rollback | Candidate Master | [`dsu_rollback.cpp`](02_data_structures/dsu_rollback/dsu_rollback.cpp) | [guide](02_data_structures/dsu_rollback/dsu_rollback.html) |
| Li Chao tree (lines, min/max at a point) | Candidate Master | [`li_chao_tree.cpp`](02_data_structures/li_chao_tree/li_chao_tree.cpp) | [guide](02_data_structures/li_chao_tree/li_chao_tree.html) |
| Mo's algorithm | Candidate Master | [`mo_algorithm.cpp`](02_data_structures/mo_algorithm/mo_algorithm.cpp) | [guide](02_data_structures/mo_algorithm/mo_algorithm.html) |
| Persistent segment tree | Candidate Master | [`persistent_segment_tree.cpp`](02_data_structures/persistent_segment_tree/persistent_segment_tree.cpp) | [guide](02_data_structures/persistent_segment_tree/persistent_segment_tree.html) |
| Implicit treap (rope) | Master | [`treap.cpp`](02_data_structures/treap/treap.cpp) | [guide](02_data_structures/treap/treap.html) |

### Trees

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Euler tour (tree flattening) | Specialist | [`euler_tour.cpp`](03_trees/euler_tour/euler_tour.cpp) | [guide](03_trees/euler_tour/euler_tour.html) |
| Lowest Common Ancestor (binary lifting) | Specialist | [`lca.cpp`](03_trees/lca/lca.cpp) | [guide](03_trees/lca/lca.html) |
| Rerooting DP | Expert | [`rerooting.cpp`](03_trees/rerooting/rerooting.cpp) | [guide](03_trees/rerooting/rerooting.html) |
| DSU on tree (small-to-large, "sack") | Candidate Master | [`dsu_on_tree.cpp`](03_trees/dsu_on_tree/dsu_on_tree.cpp) | [guide](03_trees/dsu_on_tree/dsu_on_tree.html) |
| Heavy-Light Decomposition | Candidate Master | [`hld.cpp`](03_trees/hld/hld.cpp) | [guide](03_trees/hld/hld.html) |
| Centroid decomposition | Master | [`centroid_decomposition.cpp`](03_trees/centroid_decomposition/centroid_decomposition.cpp) | [guide](03_trees/centroid_decomposition/centroid_decomposition.html) |
| Link-Cut Tree | LGM | [`link_cut_tree.cpp`](03_trees/link_cut_tree/link_cut_tree.cpp) | [guide](03_trees/link_cut_tree/link_cut_tree.html) |

### Graphs

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| BFS, DFS and graph basics | Newbie | [`bfs_dfs.cpp`](04_graphs/bfs_dfs/bfs_dfs.cpp) | [guide](04_graphs/bfs_dfs/bfs_dfs.html) |
| Dijkstra's shortest paths | Pupil | [`dijkstra.cpp`](04_graphs/dijkstra/dijkstra.cpp) | [guide](04_graphs/dijkstra/dijkstra.html) |
| Floyd-Warshall (all-pairs shortest paths) | Pupil | [`floyd_warshall.cpp`](04_graphs/floyd_warshall/floyd_warshall.cpp) | [guide](04_graphs/floyd_warshall/floyd_warshall.html) |
| Minimum spanning tree (Kruskal & Prim) | Pupil | [`mst.cpp`](04_graphs/mst/mst.cpp) | [guide](04_graphs/mst/mst.html) |
| Topological sort | Pupil | [`topological_sort.cpp`](04_graphs/topological_sort/topological_sort.cpp) | [guide](04_graphs/topological_sort/topological_sort.html) |
| Bellman-Ford (negative weights, negative cycles) | Specialist | [`bellman_ford.cpp`](04_graphs/bellman_ford/bellman_ford.cpp) | [guide](04_graphs/bellman_ford/bellman_ford.html) |
| Bipartite matching (Hopcroft-Karp) | Expert | [`hopcroft_karp.cpp`](04_graphs/hopcroft_karp/hopcroft_karp.cpp) | [guide](04_graphs/hopcroft_karp/hopcroft_karp.html) |
| Bridges, articulation points, 2-edge-connected components | Expert | [`bridges_articulation.cpp`](04_graphs/bridges_articulation/bridges_articulation.cpp) | [guide](04_graphs/bridges_articulation/bridges_articulation.html) |
| Eulerian path & circuit (Hierholzer) | Expert | [`euler_path.cpp`](04_graphs/euler_path/euler_path.cpp) | [guide](04_graphs/euler_path/euler_path.html) |
| Strongly Connected Components | Expert | [`scc.cpp`](04_graphs/scc/scc.cpp) | [guide](04_graphs/scc/scc.html) |
| 2-SAT | Candidate Master | [`two_sat.cpp`](04_graphs/two_sat/two_sat.cpp) | [guide](04_graphs/two_sat/two_sat.html) |
| Maximum flow (Dinic) and minimum cut | Master | [`dinic.cpp`](04_graphs/dinic/dinic.cpp) | [guide](04_graphs/dinic/dinic.html) |
| Minimum-cost flow | Master | [`min_cost_flow.cpp`](04_graphs/min_cost_flow/min_cost_flow.cpp) | [guide](04_graphs/min_cost_flow/min_cost_flow.html) |

### Math

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Modular arithmetic (ModInt) | Pupil | [`modint.cpp`](05_math/modint/modint.cpp) | [guide](05_math/modint/modint.html) |
| Sieve (linear sieve, smallest prime factor) | Pupil | [`sieve.cpp`](05_math/sieve/sieve.cpp) | [guide](05_math/sieve/sieve.html) |
| Combinatorics (n choose k mod p) | Specialist | [`combinatorics.cpp`](05_math/combinatorics/combinatorics.cpp) | [guide](05_math/combinatorics/combinatorics.html) |
| Number theory toolkit | Specialist | [`number_theory.cpp`](05_math/number_theory/number_theory.cpp) | [guide](05_math/number_theory/number_theory.html) |
| Matrix exponentiation | Expert | [`matrix.cpp`](05_math/matrix/matrix.cpp) | [guide](05_math/matrix/matrix.html) |
| XOR basis (linear basis over GF(2)) | Candidate Master | [`xor_basis.cpp`](05_math/xor_basis/xor_basis.cpp) | [guide](05_math/xor_basis/xor_basis.html) |
| FFT / NTT (fast polynomial multiplication) | Master | [`fft_ntt.cpp`](05_math/fft_ntt/fft_ntt.cpp) | [guide](05_math/fft_ntt/fft_ntt.html) |
| Gaussian elimination (linear systems) | Master | [`gaussian_elimination.cpp`](05_math/gaussian_elimination/gaussian_elimination.cpp) | [guide](05_math/gaussian_elimination/gaussian_elimination.html) |
| Fast Walsh-Hadamard transform (XOR / AND / OR convolution) | Grandmaster | [`fwht.cpp`](05_math/fwht/fwht.cpp) | [guide](05_math/fwht/fwht.html) |
| Miller-Rabin & Pollard's rho (64-bit factorisation) | Grandmaster | [`miller_rabin_pollard.cpp`](05_math/miller_rabin_pollard/miller_rabin_pollard.cpp) | [guide](05_math/miller_rabin_pollard/miller_rabin_pollard.html) |

### Strings

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Prefix function & KMP | Specialist | [`prefix_function.cpp`](06_strings/prefix_function/prefix_function.cpp) | [guide](06_strings/prefix_function/prefix_function.html) |
| String hashing (rolling hash) | Specialist | [`string_hashing.cpp`](06_strings/string_hashing/string_hashing.cpp) | [guide](06_strings/string_hashing/string_hashing.html) |
| Z-function | Specialist | [`z_function.cpp`](06_strings/z_function/z_function.cpp) | [guide](06_strings/z_function/z_function.html) |
| Manacher's algorithm (all palindromes) | Expert | [`manacher.cpp`](06_strings/manacher/manacher.cpp) | [guide](06_strings/manacher/manacher.html) |
| Aho-Corasick (multi-pattern matching) | Candidate Master | [`aho_corasick.cpp`](06_strings/aho_corasick/aho_corasick.cpp) | [guide](06_strings/aho_corasick/aho_corasick.html) |
| Suffix array + LCP | Master | [`suffix_array.cpp`](06_strings/suffix_array/suffix_array.cpp) | [guide](06_strings/suffix_array/suffix_array.html) |
| Palindromic tree (eertree) | Grandmaster | [`palindromic_tree.cpp`](06_strings/palindromic_tree/palindromic_tree.cpp) | [guide](06_strings/palindromic_tree/palindromic_tree.html) |
| Suffix automaton | Grandmaster | [`suffix_automaton.cpp`](06_strings/suffix_automaton/suffix_automaton.cpp) | [guide](06_strings/suffix_automaton/suffix_automaton.html) |

### Dynamic programming

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Knapsack family | Pupil | [`knapsack.cpp`](07_dp/knapsack/knapsack.cpp) | [guide](07_dp/knapsack/knapsack.html) |
| Longest increasing subsequence | Pupil | [`lis.cpp`](07_dp/lis/lis.cpp) | [guide](07_dp/lis/lis.html) |
| Bitmask DP | Expert | [`bitmask_dp.cpp`](07_dp/bitmask_dp/bitmask_dp.cpp) | [guide](07_dp/bitmask_dp/bitmask_dp.html) |
| Digit DP | Expert | [`digit_dp.cpp`](07_dp/digit_dp/digit_dp.cpp) | [guide](07_dp/digit_dp/digit_dp.html) |
| SOS DP (sum over subsets) | Candidate Master | [`sos_dp.cpp`](07_dp/sos_dp/sos_dp.cpp) | [guide](07_dp/sos_dp/sos_dp.html) |
| DP optimizations (D&C, Knuth, CHT, Aliens) | Grandmaster | [`dp_optimizations.cpp`](07_dp/dp_optimizations/dp_optimizations.cpp) | [guide](07_dp/dp_optimizations/dp_optimizations.html) |

### Geometry

| Topic | Level | Snippet | Guide |
|---|---|---|---|
| Geometry basics (points, vectors, segments, polygons) | Specialist | [`point.cpp`](08_geometry/point/point.cpp) | [guide](08_geometry/point/point.html) |
| Convex hull & rotating calipers | Expert | [`convex_hull.cpp`](08_geometry/convex_hull/convex_hull.cpp) | [guide](08_geometry/convex_hull/convex_hull.html) |
