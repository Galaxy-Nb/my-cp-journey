// STL reference for competitive programming.
// Every block is runnable: compile and run this file to see each tool in action.
// g++ -std=c++17 -O2 stl_reference.cpp -o stl && ./stl
#include <algorithm>
#include <array>
#include <bitset>
#include <deque>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <chrono>

using namespace std;

template <class C> void show(const string& name, const C& c) {
    cout << name << ": ";
    for (const auto& x : c) cout << x << ' ';
    cout << '\n';
}

// Anti-hack hash for unordered_map / unordered_set (prevents adversarial collisions on Codeforces).
struct SafeHash {
    static unsigned long long splitmix64(unsigned long long x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(unsigned long long x) const {
        static const unsigned long long seed = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + seed);
    }
};

void demo_pair_tuple() {
    pair<int, string> p = {3, "abc"};
    auto [num, word] = p;                          // structured binding
    tuple<int, char, double> t = {1, 'x', 2.5};
    cout << "pair: " << num << ' ' << word << "  tuple get<2>: " << get<2>(t) << '\n';
    vector<pair<int, int>> v = {{2, 1}, {1, 5}, {2, 0}};
    sort(v.begin(), v.end());                      // pairs compare by first, then second
    for (auto [a, b] : v) cout << '(' << a << ',' << b << ") ";
    cout << '\n';
}

void demo_vector() {
    vector<int> v = {5, 1, 4};
    v.push_back(2);                                // O(1) amortized
    v.emplace_back(3);
    v.pop_back();                                  // remove last
    v.insert(v.begin() + 1, 9);                    // O(n)
    v.erase(v.begin());                            // O(n)
    show("vector", v);
    vector<vector<int>> grid(3, vector<int>(4, 0)); // 3x4 filled with 0
    v.assign(5, 7);                                // five 7s
    v.resize(3);
    cout << "size=" << v.size() << " empty=" << v.empty() << " back=" << v.back() << '\n';
    v.clear();
    (void)grid;
}

void demo_sort_search() {
    vector<int> v = {7, 2, 9, 2, 5};
    sort(v.begin(), v.end());                                  // ascending, O(n log n)
    sort(v.begin(), v.end(), greater<int>());                  // descending
    sort(v.begin(), v.end(), [](int a, int b) { return a < b; }); // custom comparator (strict!)
    stable_sort(v.begin(), v.end());                           // keeps order of equal elements
    show("sorted", v);
    // On SORTED ranges:
    auto lb = lower_bound(v.begin(), v.end(), 5) - v.begin();  // first index with v[i] >= 5
    auto ub = upper_bound(v.begin(), v.end(), 5) - v.begin();  // first index with v[i] > 5
    bool has = binary_search(v.begin(), v.end(), 9);
    auto [lo, hi] = equal_range(v.begin(), v.end(), 2);        // all copies of 2
    cout << "lb=" << lb << " ub=" << ub << " has9=" << has << " count2=" << (hi - lo) << '\n';
    v.erase(unique(v.begin(), v.end()), v.end());               // remove duplicates (after sort)
    show("unique", v);
    vector<int> w = {4, 1, 3, 5, 2};
    nth_element(w.begin(), w.begin() + 2, w.end());            // w[2] = 3rd smallest, O(n)
    partial_sort(w.begin(), w.begin() + 2, w.end());           // first 2 sorted
    cout << "nth: " << w[2] << '\n';
}

void demo_algorithms() {
    vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};
    cout << "min=" << *min_element(v.begin(), v.end())
         << " max=" << *max_element(v.begin(), v.end())
         << " sum=" << accumulate(v.begin(), v.end(), 0LL)        // 0LL so the sum is long long!
         << " count1=" << count(v.begin(), v.end(), 1)
         << " evens=" << count_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }) << '\n';
    auto it = find(v.begin(), v.end(), 5);
    cout << "found 5 at " << (it - v.begin()) << '\n';
    reverse(v.begin(), v.end());
    rotate(v.begin(), v.begin() + 2, v.end());                   // left rotate by 2
    vector<int> pre(v.size());
    partial_sum(v.begin(), v.end(), pre.begin());                // prefix sums
    vector<int> id(5);
    iota(id.begin(), id.end(), 0);                               // 0 1 2 3 4
    show("iota", id);
    vector<int> p = {1, 2, 3};
    do { show("perm", p); } while (next_permutation(p.begin(), p.end()));  // all n! orders
    cout << "gcd=" << gcd(12, 18) << " lcm=" << lcm(4, 6) << '\n';
    cout << "all positive=" << all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << '\n';
    mt19937 rng(42);
    shuffle(v.begin(), v.end(), rng);
    fill(v.begin(), v.end(), 0);
}

void demo_string() {
    string s = "hello";
    s += " world";
    s.push_back('!');
    cout << s.substr(6, 5) << ' ' << s.find("world") << ' ' << (s.find("xyz") == string::npos) << '\n';
    string num = to_string(12345);
    long long back = stoll(num);
    reverse(s.begin(), s.end());
    sort(num.begin(), num.end());
    cout << num << ' ' << back << ' ' << s.size() << '\n';
    char c = 'a';
    cout << (char)toupper(c) << ' ' << isdigit('7') << ' ' << (c - 'a') << '\n';
}

void demo_stack_queue_deque() {
    stack<int> st; st.push(1); st.push(2);
    cout << "stack top=" << st.top() << '\n'; st.pop();
    queue<int> q; q.push(1); q.push(2);
    cout << "queue front=" << q.front() << " back=" << q.back() << '\n'; q.pop();
    deque<int> dq; dq.push_back(1); dq.push_front(0); dq.push_back(2);
    cout << "deque " << dq.front() << ' ' << dq.back() << ' ' << dq[1] << '\n';
    dq.pop_front(); dq.pop_back();
}

void demo_priority_queue() {
    priority_queue<int> maxheap;                                   // largest on top
    priority_queue<int, vector<int>, greater<int>> minheap;        // smallest on top
    for (int x : {5, 1, 8, 3}) maxheap.push(x), minheap.push(x);
    cout << "maxheap top=" << maxheap.top() << " minheap top=" << minheap.top() << '\n';
    auto cmp = [](const pair<int, int>& a, const pair<int, int>& b) { return a.second > b.second; };
    priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> custom(cmp);
    custom.push({1, 50}); custom.push({2, 10});
    cout << "custom top id=" << custom.top().first << '\n';       // smallest .second on top
}

void demo_set_multiset() {
    set<int> s = {5, 1, 3};
    s.insert(2); s.erase(5);
    cout << "set has 3: " << s.count(3) << " first=" << *s.begin() << " last=" << *s.rbegin() << '\n';
    auto it = s.lower_bound(2);                                     // USE s.lower_bound, NOT std::lower_bound (that is O(n))
    if (it != s.end()) cout << "first >= 2: " << *it << '\n';
    if (it != s.begin()) cout << "last < 2: " << *prev(it) << '\n';
    multiset<int> ms = {1, 1, 2};
    ms.erase(ms.find(1));                                           // erase ONE copy
    // ms.erase(1) would erase ALL copies!
    cout << "multiset count1=" << ms.count(1) << '\n';
    for (auto x : s) cout << x << ' ';
    cout << '\n';
}

void demo_map() {
    map<string, int> freq;
    for (string w : {"a", "b", "a"}) freq[w]++;                     // operator[] creates missing keys with 0
    for (auto& [k, v] : freq) cout << k << ':' << v << ' ';
    cout << '\n';
    if (freq.count("z") == 0) cout << "z missing\n";
    auto it = freq.find("a");
    if (it != freq.end()) cout << "a -> " << it->second << '\n';
    auto first_ge = freq.lower_bound("b");
    cout << "first key >= b: " << first_ge->first << '\n';
    freq.erase("a");
    unordered_map<long long, int, SafeHash> fast;                  // O(1) average, use SafeHash on CF
    fast.reserve(1 << 10);
    fast[1000000007LL] = 1;
    unordered_set<int> us = {1, 2, 3};
    cout << "unordered: " << fast[1000000007LL] << ' ' << us.count(2) << '\n';
}

void demo_bitset() {
    bitset<16> b(0b1011);
    b.set(5); b.reset(0); b.flip(1);
    cout << b << " count=" << b.count() << " test3=" << b.test(3) << '\n';
    bitset<16> c = b << 2;
    cout << (b & c) << ' ' << (b | c) << ' ' << (b ^ c) << '\n';
    cout << "first set bit: " << b._Find_first() << '\n';          // GCC extension
}

void demo_builtin_bits() {
    unsigned x = 0b101100;
    long long y = 1LL << 40;
    cout << "popcount=" << __builtin_popcount(x)
         << " ctz=" << __builtin_ctz(x)                             // trailing zeros (x != 0)
         << " clz=" << __builtin_clz(x)                             // leading zeros in 32 bits (x != 0)
         << " highest bit=" << 31 - __builtin_clz(x)
         << " popcountll=" << __builtin_popcountll(y) << '\n';
}

void demo_list() {
    list<int> l = {1, 2, 3};
    auto it = next(l.begin());
    l.insert(it, 9);                                                // O(1) insert anywhere given an iterator
    l.erase(it);
    show("list", l);
}

void demo_misc() {
    array<int, 3> a = {3, 1, 2};
    sort(a.begin(), a.end());
    show("array", a);
    int x = 5, y = 7;
    swap(x, y);
    cout << max({1, 9, 4}) << ' ' << min(x, y) << ' ' << abs(-3) << '\n';
    vector<int> v = {1, 2, 3, 4};
    vector<int> out;
    copy_if(v.begin(), v.end(), back_inserter(out), [](int z) { return z % 2; });
    show("odds", out);
    vector<int> sq(v.size());
    transform(v.begin(), v.end(), sq.begin(), [](int z) { return z * z; });
    show("squares", sq);
    vector<int> s1 = {1, 2, 3}, s2 = {2, 3, 4}, inter, uni;
    set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(inter));
    set_union(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(uni));
    show("intersection", inter);
    show("union", uni);
}

int main() {
    demo_pair_tuple();
    demo_vector();
    demo_sort_search();
    demo_algorithms();
    demo_string();
    demo_stack_queue_deque();
    demo_priority_queue();
    demo_set_multiset();
    demo_map();
    demo_bitset();
    demo_builtin_bits();
    demo_list();
    demo_misc();
    return 0;
}
