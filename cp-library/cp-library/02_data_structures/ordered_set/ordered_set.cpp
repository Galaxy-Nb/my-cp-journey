// Order-statistics tree (GNU policy-based data structure). GCC only (works on Codeforces).
//
//   ordered_set<int> s;   s.insert(x);  s.erase(x);
//   *s.find_by_order(k)   -> k-th smallest element (0-indexed)
//   s.order_of_key(x)     -> number of elements strictly smaller than x
//
// For duplicates use OrderedMultiset<T> below (stores (value, unique id) pairs).
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template <class T, class Cmp = std::less<T>>
using ordered_set = __gnu_pbds::tree<T, __gnu_pbds::null_type, Cmp, __gnu_pbds::rb_tree_tag,
                                     __gnu_pbds::tree_order_statistics_node_update>;

template <class K, class V, class Cmp = std::less<K>>
using ordered_map = __gnu_pbds::tree<K, V, Cmp, __gnu_pbds::rb_tree_tag,
                                     __gnu_pbds::tree_order_statistics_node_update>;

template <class T>
struct OrderedMultiset {
    ordered_set<std::pair<T, int>> s;
    int next_id = 0;

    void insert(const T& x) { s.insert({x, next_id++}); }
    // Erase ONE copy of x. Returns false if x is absent.
    bool erase(const T& x) {
        auto it = s.lower_bound({x, -1});
        if (it == s.end() || it->first != x) return false;
        s.erase(it);
        return true;
    }
    int size() const { return (int)s.size(); }
    // k-th smallest, 0-indexed.
    T kth(int k) const { return s.find_by_order(k)->first; }
    // Number of elements < x.
    int count_less(const T& x) const { return (int)s.order_of_key({x, -1}); }
    // Number of elements <= x.
    int count_less_equal(const T& x) const { return (int)s.order_of_key({x, next_id}); }
    int count(const T& x) const { return count_less_equal(x) - count_less(x); }
};
