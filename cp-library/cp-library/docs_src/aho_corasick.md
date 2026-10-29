---
title: Aho-Corasick (multi-pattern matching)
level: Candidate Master
summary: Search for many patterns at once in O(text + total pattern length); an automaton for DP over "avoid these words".
---
## Part 1 — Using it (black box)

**When to use.** Many patterns, one (or many) texts: count occurrences of each pattern, check if any forbidden word appears, DP "number of strings of length n containing/avoiding these words" (states = automaton nodes).

```cpp
AhoCorasick<26, 'a'> ac;
int id = ac.add(pattern);         // ids 0, 1, 2, ...
ac.build();                       // call once after adding everything
vector<long long> c = ac.count_each(text);   // c[id] = occurrences of pattern id
long long total = ac.count_total(text);      // occurrences of all patterns together
// automaton for DP:
ac.go[state][c];      // next state after reading letter c (always defined after build)
ac.link[state];       // suffix link
ac.out_count[state];  // number of patterns ending here, including via suffix links
ac.terminal[state];   // pattern ids ending exactly at this node
```

| | Time |
|---|---|
| `add` | O(length) |
| `build` | O(nodes · ALPHA) |
| `count_each`, `count_total` | O(|text| + nodes) |

## Part 2 — How it works inside

**Start with a trie** of all patterns. Reading the text, we want to stay at the node for the **longest suffix of what we've read** that is also a prefix of some pattern.

**Suffix links.** For node v (string w), `link[v]` is the node for the longest proper suffix of w that is in the trie. It's KMP's failure function generalised to many patterns. Computed by BFS (shallow nodes first): the link of child `go[v][c]` is `go[link[v]][c]`.

**Complete transitions.** If v has no child for letter c, set `go[v][c] = go[link[v]][c]` — "fail over" to the suffix and try there. After BFS every state has a transition for every letter, so text processing is one array lookup per character.

**Counting matches.** When we are at state v, every pattern that is a suffix of v's string ends here — those are v, link[v], link[link[v]], …. `out_count` sums this chain in BFS order (link is shallower, so already computed). For per-pattern counts, record how often each state is visited, then push visit counts up the link tree in reverse BFS order, so each node ends up with the number of times its string occurred.

## Practice problems

- [CF 1202E — You Are Given Some Strings...](https://codeforces.com/problemset/problem/1202/E) — occurrences ending/starting at each position, twice (forward and reversed).
- [CF 963D — Frequency of String](https://codeforces.com/problemset/problem/963/D) — all occurrence positions of distinct patterns (total is O(n√n)).
- [CF 696D — Legen...](https://codeforces.com/problemset/problem/696/D) — max happiness over the automaton, matrix power in (max, +).
