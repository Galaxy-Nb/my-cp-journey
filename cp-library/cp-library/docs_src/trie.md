---
title: Trie (prefix tree)
level: Specialist
summary: Store many strings so that "how many words start with p?" and "is w present?" take O(|p|).
---
## Part 1 — Using it (black box)

**In one line:** stores a dictionary of strings as a tree of letters, so "how many words start with p?" and "is w in the set?" cost O(length of the word), not O(number of words).

### When to use it

A trie shines when questions are about **prefixes**:

- count / list the words that begin with a given prefix (autocomplete);
- longest common prefix of a set of words;
- "word break" DP: from position i of a text, walk the trie to find every dictionary word that starts there;
- games played by building a string letter by letter (each trie node is a game state);
- counting distinct substrings of a short string (insert every suffix; number of nodes − 1).

**Signals in the statement:** a dictionary of words with total length ≤ 10⁶, prefix queries, "starts with", "the string is built one character at a time".

**Use something else when:** you only need exact membership → `set<string>` / hashing; many patterns searched inside a long text → Aho-Corasick (a trie plus failure links); XOR questions on numbers → binary trie.

### Interface

The alphabet is a template parameter: `Trie<26, 'a'>` (default, lowercase), `Trie<26, 'A'>` uppercase, `Trie<10, '0'>` digits, `Trie<2, '0'>` binary strings.

| Call | What it does / returns | Time |
|---|---|---|
| `Trie<> t;` | empty trie (just the root) | O(1) |
| `t.insert(s)` / `t.insert(s, times)` | add one (or `times`) copies of s | O(|s|) |
| `t.count(s)` | how many copies of exactly s were inserted | O(|s|) |
| `t.count_prefix(p)` | how many inserted words start with p (`count_prefix("")` = all words) | O(|p|) |
| `t.erase(s)` | remove one copy; returns `false` if s isn't present | O(|s|) |
| `t.size()` | number of words stored | O(1) |
| `t.walk(s)` | node id reached by spelling s, or −1 | O(|s|) |
| `t.nodes[v].next[c]`, `.pass`, `.end` | raw node data: child for letter index c (−1 if none), #words through v, #words ending at v | O(1) |

### How to use it, step by step

1. Pick the alphabet (characters must be in `[BASE, BASE + ALPHA)`, otherwise memory is corrupted).
2. Insert all words.
3. Ask `count` / `count_prefix`, or walk the raw nodes for custom DP (start at node 0, follow `next[ch − BASE]`).

### Worked example

*Problem:* a contact list; commands `add name`, `find prefix` (print how many contacts start with it), `del name`.

```example
// paste: trie
int main() {
    int q;
    cin >> q;
    Trie<> t;
    while (q--) {
        string op, s;
        cin >> op >> s;
        if (op == "add") t.insert(s);
        else if (op == "del") t.erase(s);
        else cout << t.count_prefix(s) << '\n';
    }
    cout << "total " << t.size() << ", exact 'hack': " << t.count("hack") << '\n';
}
```

```input
6
add hack
add hackerrank
add hacker
find hac
del hacker
find hacke
```

```output
3
1
total 2, exact 'hack': 1
```

### Gotchas

- Memory: (total inserted characters + 1) × ALPHA × 4 bytes. 10⁶ characters × 26 ≈ 104 MB — check the limit.
- `erase` never frees nodes; counters just drop to 0, which is what `count_prefix` reads.
- Characters outside the alphabet (e.g. uppercase in a lowercase trie) are not checked — convert input first.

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
