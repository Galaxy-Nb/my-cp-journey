// Contest boilerplate. Copy this file as main.cpp at the start of every problem.
// Every snippet in this library compiles when pasted at the "PASTE LIBRARY SNIPPETS HERE" line.
// Compile:  g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL main.cpp -o main
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <chrono>
#include <climits>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

template <class T> bool chmin(T& a, const T& b) { return b < a ? (a = b, true) : false; }
template <class T> bool chmax(T& a, const T& b) { return a < b ? (a = b, true) : false; }

#ifdef LOCAL
template <class T> void dbg_one(const T& x) { cerr << x; }
template <class A, class B> void dbg_one(const pair<A, B>& p) { cerr << '(' << p.first << ", " << p.second << ')'; }
template <class T> void dbg_one(const vector<T>& v) { cerr << '['; for (size_t i = 0; i < v.size(); i++) { if (i) cerr << ", "; dbg_one(v[i]); } cerr << ']'; }
template <class... Ts> void dbg_all(const Ts&... xs) { ((dbg_one(xs), cerr << ' '), ...); cerr << '\n'; }
#define dbg(...) cerr << "[" << #__VA_ARGS__ << "] = ", dbg_all(__VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif

mt19937_64 rng((ull)chrono::steady_clock::now().time_since_epoch().count());

// ======================= PASTE LIBRARY SNIPPETS HERE =======================

// ===========================================================================

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    cout << accumulate(a.begin(), a.end(), 0LL) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;  // remove this line if the problem has a single test case
    while (t--) solve();
    return 0;
}
