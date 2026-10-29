---
title: Trie (prefix tree)
level: Specialist
summary: Store many strings so that "how many words start with p?" and "is w present?" take O(|p|).
---
## Part 1 — Using it (black box)

**When to use.** Prefix questions over a dictionary: count words with a given prefix, autocomplete, longest common prefix, DP over a dictionary (word break), XOR problems (see the binary trie).

```cpp
Trie<> t;                 // alphabet 'a'..'z'.   Trie<10, '0'> for digits, Trie<26, 'A'> for capitals
t.insert("apple");        // duplicates are counted
t.count("apple");         // how many times "apple" was inserted
t.count_prefix("app");    // how many inserted words start with "app"
t.erase("apple");         // remove one copy (false if absent)
t.size();                 // number of words
int v = t.walk("ap");     // node id for custom DP (-1 if not present); t.nodes[v].next[c]
```

| Operation | Time |
|---|---|
| `insert`, `count`, `count_prefix`, `erase`, `walk` | O(length) |
| memory | (total characters + 1) × ALPHA ints |

> **Gotcha.** Memory: 10⁶ total characters × 26 children × 4 bytes ≈ 104 MB. If that's too much, use a smaller alphabet or `map<char,int>` children.

## Part 2 — How it works inside

A trie is a tree where each edge is a letter and each node is a **prefix**. The root is the empty string; following edges a → p → p spells "app". Words sharing a prefix share the same path, like folders: `a/p/p/l/e` and `a/p/p/l/y` share `a/p/p/l`.

Each node keeps:

- `next[c]` — child for letter c (−1 if none);
- `pass` — how many inserted words pass **through** this node, i.e. have this prefix;
- `end` — how many words **end** exactly here.

`insert` walks the letters, creating missing children and incrementing `pass` along the way, then `end` at the last node. `count_prefix(p)` simply walks p and reads `pass`. `erase` walks again decrementing; nodes are not freed (simpler and faster), their counters just become 0.

## Practice problems

- [CF 455B — A Lot of Games](https://codeforces.com/problemset/problem/455/B) — game on a trie of the given strings.
- [CF 271D — Good Substrings](https://codeforces.com/problemset/problem/271/D) — count distinct substrings by inserting all suffixes into a trie.
- [CF 514C — Watto and Mechanism](https://codeforces.com/problemset/problem/514/C) — search with one mismatch (trie DFS or hashing).
