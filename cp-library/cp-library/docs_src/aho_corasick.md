---
title: Aho-Corasick (multi-pattern matching)
level: Candidate Master
summary: Search for many patterns at once in O(text + total pattern length); an automaton for DP over "avoid these words".
---
## Part 1 — Using it (black box)

**In one line:** builds one automaton from many patterns, then scans a text once and finds **all occurrences of all patterns** in O(text + total pattern length).

### When to use it

Running KMP once per pattern costs O(k · |text|) for k patterns. Aho-Corasick handles them together:

- count how many times each of many words appears in a text;
- check whether a text contains any "forbidden" word;
- **DP over strings that avoid / must contain some words**: the automaton's states are "how much of some pattern we're currently matching", so dp[length][state] counts strings (often combined with matrix power for huge lengths);
- for each position of the text, how many patterns end there (`out_count`).

**Signals in the statement:** "a dictionary of patterns" with total length up to 10⁵–10⁶, "count occurrences of each", "strings of length n that contain none of the given words".

**Use something else when:** one pattern → KMP / Z / hashing; patterns arrive online → harder (not this tool).

### Interface

Alphabet is a template parameter: `AhoCorasick<26, 'a'>` for lowercase letters.

| Call / field | Meaning | Time |
|---|---|---|
| `AhoCorasick<26, 'a'> ac;` | empty automaton | |
| `int id = ac.add(p)` | add pattern p; ids are 0, 1, 2, … (duplicates get separate ids) | O(|p|) |
| `ac.build()` | finish construction — call once after all `add`s | O(states · ALPHA) |
| `ac.count_each(text)` | `vector<long long>`: occurrences of every pattern id in text (overlaps counted) | O(|text| + states) |
| `ac.count_total(text)` | total number of occurrences of all patterns | O(|text|) |
| `ac.go[v][c]` | next state from state v on letter index c (always defined after `build`) | O(1) |
| `ac.link[v]` | suffix link (longest proper suffix that is also a trie node) | O(1) |
| `ac.out_count[v]` | number of patterns that end when reaching state v (including via suffix links) | O(1) |
| `ac.terminal[v]` | ids of patterns ending exactly at node v | |

State 0 is the root (empty string).

### How to use it, step by step

1. `add` every pattern, then `build()`.
2. For counting, call `count_each(text)`.
3. For DP: states are 0..`go.size()−1`; transition `v → go[v][c]`; a state is "bad" if `out_count[v] > 0` (it completes some pattern).

### Worked example

*Problem:* given k patterns and a text, print how many times each pattern occurs, the total, and the number of strings of length 3 over {a, b} that contain no pattern (a small DP over the automaton).

```example
// paste: aho_corasick
int main() {
    int k;
    cin >> k;
    AhoCorasick<26, 'a'> ac;
    for (int i = 0; i < k; i++) { string p; cin >> p; ac.add(p); }
    ac.build();
    string text;
    cin >> text;
    for (long long c : ac.count_each(text)) cout << c << ' ';
    cout << "| total " << ac.count_total(text) << '\n';
    int S = ac.go.size();
    vector<long long> dp(S, 0);
    dp[0] = 1;
    for (int len = 0; len < 3; len++) {
        vector<long long> nd(S, 0);
        for (int v = 0; v < S; v++)
            for (int c = 0; c < 2; c++) {                // letters 'a' and 'b'
                int u = ac.go[v][c];
                if (ac.out_count[u] == 0) nd[u] += dp[v];
            }
        dp = nd;
    }
    cout << accumulate(dp.begin(), dp.end(), 0LL) << '\n';
}
```

```input
3
ab
bab
bb
abababb
```

```output
3 2 1 | total 6
2
```

(In "abababb": "ab" occurs at positions 1, 3, 5, "bab" at 2 and 4, "bb" at 6. For the DP: avoiding "ab" and "bb" means no letter may be followed by 'b', so the only strings of length 3 are "aaa" and "baa".)

### Gotchas

- Characters must be in `[BASE, BASE + ALPHA)`.
- Memory: states × ALPHA ints — 10⁶ total pattern length × 26 ≈ 104 MB.
- `count_each` counts overlapping occurrences; identical patterns each get the full count.

## Part 2 — How it works inside

**Start with a trie** of all patterns. Reading the text, we want to stay at the node for the **longest suffix of what we've read** that is also a prefix of some pattern.

**Suffix links.** For node v (string w), `link[v]` is the node for the longest proper suffix of w that is in the trie. It's KMP's failure function generalised to many patterns. Computed by BFS (shallow nodes first): the link of child `go[v][c]` is `go[link[v]][c]`.

**Complete transitions.** If v has no child for letter c, set `go[v][c] = go[link[v]][c]` — "fail over" to the suffix and try there. After BFS every state has a transition for every letter, so text processing is one array lookup per character.

**Counting matches.** When we are at state v, every pattern that is a suffix of v's string ends here — those are v, link[v], link[link[v]], …. `out_count` sums this chain in BFS order (link is shallower, so already computed). For per-pattern counts, record how often each state is visited, then push visit counts up the link tree in reverse BFS order, so each node ends up with the number of times its string occurred.

## Practice problems

- [CF 1202E — You Are Given Some Strings...](https://codeforces.com/problemset/problem/1202/E) — occurrences ending/starting at each position, twice (forward and reversed).
- [CF 963D — Frequency of String](https://codeforces.com/problemset/problem/963/D) — all occurrence positions of distinct patterns (total is O(n√n)).
- [CF 696D — Legen...](https://codeforces.com/problemset/problem/696/D) — max happiness over the automaton, matrix power in (max, +).
