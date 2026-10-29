---
title: Fast I/O
level: Pupil
summary: Buffered reading/writing that is several times faster than cin/cout for millions of numbers.
---
## Part 1 — Using it (black box)

**When you need it.** Usually `cin/cout` with `sync_with_stdio(false)` is enough. Use this when the input has **millions** of numbers (≥ ~5·10⁶ tokens) or the time limit is tight.

**Set up.** Paste `fast_io.cpp`, then use `fio::` functions **instead of** `cin/cout` everywhere in the program.

```cpp
int n; fio::read(n);
vector<long long> a(n); fio::read(a);      // reads all n values
string s; double d; fio::read(s, d);       // several at once
fio::println(n, s);                        // "n s\n"  (space separated)
fio::println(a);                           // vector printed with spaces
fio::float_precision = 6;  fio::println(d);
```

| Call | What it does |
|---|---|
| `fio::read(x, y, ...)` | read ints (any size, incl. `__int128`), floats, `string` (one word), `char`, or a whole vector/array; returns `false` at end of file |
| `fio::read_line(s)` | read a whole line, including spaces |
| `fio::print(x, y, ...)` | write values separated by spaces (no newline) |
| `fio::println(...)` | same, then `'\n'` |
| `fio::float_precision` | digits after the decimal point (default 10) |
| `fio::flush()` | force output now (needed for **interactive** problems after each query) |

**Time:** O(total characters), about 3–5× faster than synced `cin`.

> **Gotchas.** Never mix `fio` with `cin`/`scanf` (they have separate buffers). Output is flushed automatically when the program ends; in interactive problems call `fio::flush()` after every query.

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
