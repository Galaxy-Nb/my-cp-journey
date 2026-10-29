---
title: 2-SAT
level: Candidate Master
summary: Decide if boolean variables can satisfy many "A or B" constraints, and produce an assignment — O(n + m).
---
## Part 1 — Using it (black box)

**When to use.** Each item has two choices (on/off, left/right, group A/B) and every constraint involves at most **two** items: "if x then not y", "x and y can't both be true", "exactly one of them". (Three-item constraints are NP-hard in general — 3-SAT.)

```cpp
// Requires SCC (04_graphs/scc/scc.cpp)
TwoSAT ts(n);
ts.add_clause(i, true, j, false);       // x_i OR (NOT x_j)
ts.add_implication(i, true, j, true);   // x_i -> x_j
ts.must_be(i, false);                   // x_i = false
ts.at_most_one(i, true, j, true);       // not both
ts.equal(i, j);  ts.different(i, j);
if (ts.satisfiable()) { /* ts.answer[i] */ }
```

| | Time |
|---|---|
| everything | O(n + number of clauses) |

## Part 2 — How it works inside

**Implication graph.** Make two nodes per variable: "xᵢ is true" and "xᵢ is false". A clause (a ∨ b) is the same as two implications: ¬a → b and ¬b → a ("if a fails, b must hold"). Add those as directed edges.

**Contradiction.** If xᵢ implies ¬xᵢ *and* ¬xᵢ implies xᵢ (they are in the same strongly connected component), no assignment works. Otherwise a solution always exists.

**Building the answer.** Condense the graph into SCCs in topological order. For each variable, choose the literal whose component comes **later** in topological order. Intuition: a later component has fewer consequences "downstream"; choosing it can't force a contradiction, because if xᵢ is later than ¬xᵢ then no path goes from xᵢ to ¬xᵢ.

## Practice problems

- [CF 776D — The Door Problem](https://codeforces.com/problemset/problem/776/D) — each door's two switches must be equal/different.
- [CF 228E — The Road to Berland is Paved With Good Intentions](https://codeforces.com/problemset/problem/228/E) — each road toggled by its endpoints' choices.
- [CF 1215F — Radio Stations](https://codeforces.com/problemset/problem/1215/F) — 2-SAT with prefix variables for ranges.
