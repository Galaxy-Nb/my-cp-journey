---
title: Fast I/O
level: Pupil
summary: Buffered reading/writing that is several times faster than cin/cout for millions of numbers.
---
## Part 1 — Using it (black box)

**In one line:** a replacement for `cin`/`cout` that reads and writes numbers several times faster.

### When to use it

`cin`/`cout` with `sync_with_stdio(false)` (already in the template) handles about 10⁷ numbers per second, which is enough for nearly every problem. Reach for `fio` when:

- the input has **several million** numbers (e.g. n, q ≤ 10⁶ with a value per query), or
- your solution is correct but gets Time Limit Exceeded and most of the time is spent reading input (common with 10⁶+ tokens and a 1-second limit), or
- you print millions of numbers.

**Use plain `cin`/`cout` instead** for normal problems (simpler) and for reading whole lines mixed with numbers if you're not comfortable with `read_line`.

### Interface

| Call | What it does / returns | Time |
|---|---|---|
| `fio::read(x)` | reads one value into `x`. Works for `int`, `long long`, `unsigned`, `__int128`, `double`, `long double`, `char` (next non-space), `std::string` (next word), and whole containers (`vector<int> a(n); fio::read(a);` reads n values). Returns `false` at end of input. | O(characters) |
| `fio::read(x, y, z, ...)` | reads several values in order; returns `true` only if all were read | |
| `fio::read_line(s)` | reads the rest of the current line, spaces included (no `'\n'` stored) | |
| `fio::print(x, y, ...)` | writes the values separated by single spaces, **no** newline. Containers print their elements space-separated | O(characters) |
| `fio::println(x, y, ...)` | same as `print`, then `'\n'`; `fio::println()` prints just a newline | |
| `fio::float_precision` | digits after the decimal point for floats (default 10) | |
| `fio::flush()` | sends the output buffer now (needed in interactive problems) | |

Output is flushed automatically when the program ends.

### How to use it, step by step

1. Paste `fast_io.cpp` at the marker in the template.
2. In `main`, you may delete the `ios::sync_with_stdio` / `cin.tie` lines (harmless either way), and replace **every** `cin >>` with `fio::read(...)` and every `cout <<` with `fio::print` / `fio::println`.
3. Read the test-case count with `fio::read(t)` too.
4. For interactive problems, call `fio::flush()` after printing each query.

### Worked example

*Problem:* n numbers, then q queries "l r" (1-indexed, inclusive). For each, print the sum of that range. (Up to 10⁶ of each — a fast-I/O situation.)

```example
// paste: fast_io
int main() {
    int n, q;
    fio::read(n, q);
    vector<long long> a(n);
    fio::read(a);                          // reads all n values
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
    while (q--) {
        int l, r;
        fio::read(l, r);
        fio::println(pre[r] - pre[l - 1]);
    }
    double avg = (double)pre[n] / n;
    fio::float_precision = 3;
    fio::println("average", avg);
}
```

```input
5 3
4 -2 7 1 10
1 5
2 3
4 4
```

```output
20
5
1
average 4.000
```

### Gotchas

- **Never mix** `fio` with `cin`/`cout`/`scanf`/`printf` in one program: each has its own buffer and the order of data gets scrambled.
- `read` into `char` skips spaces; to read a grid row use `std::string`.
- `read_line` right after reading a number returns the (empty) rest of that number's line — call it once more to get the next line.

## Part 2 — How it works inside

**The cost being removed.** Reading one number with `cin` goes through locale handling, error checks and a virtual call per character. Here, the program reads input in big chunks of 64 KB with one `fread` system call, and parses digits itself.

**Input buffer.** `in_buf` holds the current chunk, `in_pos` is how far we have read, `in_len` how much is valid. `get_char()` returns the next byte, refilling the chunk when it is used up, and `-1` at end of file.

**Parsing an integer.** Skip whitespace, remember a leading `-`, then repeat `v = v * 10 + (c - '0')` while the character is a digit. This is the same thing you do by hand when you read "472": 4, then 47, then 472.

**Templates do the type work.** `read_one<T>` uses `if constexpr` to choose code at compile time: integers use the digit loop, floating point reads a word and converts it with `strtold`, strings read until whitespace, and anything else (a vector) loops over its elements. Variadic templates (`Ts&... xs`) let one `read` call accept any number of variables.

**Output buffer.** Characters are collected in `out_buf`; only when it is full (or at exit) do we call `fwrite` once. Printing an integer writes its digits backwards into a small array and then copies them in the right order. A global object `auto_flush_on_exit` has a destructor that runs when `main` returns, so you can't forget to flush.

## Practice problems

- [CF 1915E — Romantic Glasses](https://codeforces.com/problemset/problem/1915/E) — 2·10⁵ numbers per test across many tests.
- [CF 230B — T-primes](https://codeforces.com/problemset/problem/230/B) — 10⁵ numbers up to 10¹², fast reading + output.
- [CF 1520D — Same Differences](https://codeforces.com/problemset/problem/1520/D) — large total input.
