---
title: 2-SAT
level: Candidate Master
summary: Decide if boolean variables can satisfy many "A or B" constraints, and produce an assignment — O(n + m).
---
## Part 1 — Using it (black box)

**In one line:** decides whether n yes/no choices can satisfy a list of constraints that each involve **at most two** choices — and finds such an assignment — in linear time.

### When to use it

Many problems hide a set of boolean variables (each switch on/off, each item in group A or B, each road oriented left or right) together with pairwise rules:

| Rule in words | Call |
|---|---|
| "x or y must hold" | `add_clause(x, true, y, true)` |
| "if x then y" | `add_implication(x, true, y, true)` |
| "not both x and y" | `at_most_one(x, true, y, true)` |
| "x must be true" | `must_be(x, true)` |
| "x and y are equal" / "different" | `equal(x, y)` / `different(x, y)` |
| "if x is false then y is true" | `add_implication(x, false, y, true)` |

Any rule touching only two variables can be rewritten as a few such clauses. With rules over **three** variables the general problem (3-SAT) is NP-hard — so if you find a 2-variable structure, 2-SAT is almost certainly the intended solution.

**Signals in the statement:** "each … is either A or B", "choose for every item one of two options", "these two can't both be chosen", "if you pick x you must pick y", answer YES/NO plus a construction.

### Interface

Variables `0..n−1`; a literal is written as `(variable, value)` meaning "variable == value".

| Call | Meaning | Time |
|---|---|---|
| `TwoSAT ts(n)` | n variables | O(n) |
| `ts.add_clause(i, f, j, g)` | (x_i == f) OR (x_j == g) | O(1) |
| `ts.add_implication(i, f, j, g)` | if x_i == f then x_j == g | O(1) |
| `ts.must_be(i, f)` | x_i == f | O(1) |
| `ts.at_most_one(i, f, j, g)` | NOT (x_i == f AND x_j == g) | O(1) |
| `ts.equal(i, j)`, `ts.different(i, j)` | x_i == x_j / x_i != x_j | O(1) |
| `ts.satisfiable()` | `true` if all clauses can hold; then `ts.answer[i]` is a valid assignment | O(n + clauses) |

**Requires:** `SCC` — paste `04_graphs/scc/scc.cpp` first.

### How to use it, step by step

1. Decide what each boolean variable means ("x_i = true means switch i is on").
2. Translate each constraint into clauses with the table above.
3. Call `satisfiable()`; if true, print `answer`.

### Worked example

*Problem:* n doors, m switches. Each door is controlled by exactly two switches and is initially open (1) or closed (0). Toggling a switch flips all its doors. Can all doors be opened at once? For door d with switches a, b: if it's closed, exactly one of a, b must be toggled (`different`); if it's open, both or neither (`equal`).

```example
// paste: scc, two_sat
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> open(n);
    for (auto& x : open) cin >> x;
    vector<vector<int>> doors_switches(n);
    for (int s = 0; s < m; s++) {
        int k;
        cin >> k;
        while (k--) { int d; cin >> d; doors_switches[d - 1].push_back(s); }
    }
    TwoSAT ts(m);                          // variable s = "switch s is toggled"
    for (int d = 0; d < n; d++) {
        int a = doors_switches[d][0], b = doors_switches[d][1];
        if (open[d]) ts.equal(a, b);
        else ts.different(a, b);
    }
    if (!ts.satisfiable()) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    for (int s = 0; s < m; s++) cout << ts.answer[s];
    cout << '\n';
}
```

```input
3 3
1 0 0
2 1 3
2 1 2
2 2 3
```

```output
YES
110
```

(Door 1 uses switches 1 and 2, door 2 uses 2 and 3, door 3 uses 1 and 3. Door 1 is open, doors 2 and 3 are closed. Toggling switches 1 and 2 flips door 1 twice (it stays open) and doors 2 and 3 once each (they open). Toggling only switch 3 (`001`) would also work — the solver may print either valid assignment. With door 3 open instead, the rules s1 = s2, s2 ≠ s3, s1 = s3 contradict each other and the answer is NO.)

### Gotchas

- `answer` is just *one* valid assignment; if the problem wants a specific one (e.g. fewest true), you need more thought.
- Variables are 0-indexed; literals are (index, bool) pairs — no "negative index" encoding to remember.
- The implication graph has 2n vertices and 2·clauses edges; memory is linear.

## Part 2 — How it works inside

**Implication graph.** Make two nodes per variable: "xᵢ is true" and "xᵢ is false". A clause (a ∨ b) is the same as two implications: ¬a → b and ¬b → a ("if a fails, b must hold"). Add those as directed edges.

**Contradiction.** If xᵢ implies ¬xᵢ *and* ¬xᵢ implies xᵢ (they are in the same strongly connected component), no assignment works. Otherwise a solution always exists.

**Building the answer.** Condense the graph into SCCs in topological order. For each variable, choose the literal whose component comes **later** in topological order. Intuition: a later component has fewer consequences "downstream"; choosing it can't force a contradiction, because if xᵢ is later than ¬xᵢ then no path goes from xᵢ to ¬xᵢ.

## Practice problems

- [CF 776D — The Door Problem](https://codeforces.com/problemset/problem/776/D) — each door's two switches must be equal/different.
- [CF 228E — The Road to Berland is Paved With Good Intentions](https://codeforces.com/problemset/problem/228/E) — each road toggled by its endpoints' choices.
- [CF 1215F — Radio Stations](https://codeforces.com/problemset/problem/1215/F) — 2-SAT with prefix variables for ranges.
