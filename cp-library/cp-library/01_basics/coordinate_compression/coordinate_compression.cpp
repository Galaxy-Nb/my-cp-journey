// Coordinate compression: map arbitrary (large / negative / non-integer) values to 0..k-1
// while keeping their order.

template <class T>
struct Compressor {
    std::vector<T> vals;
    bool built = false;

    Compressor() = default;
    explicit Compressor(const std::vector<T>& v) : vals(v) { build(); }

    void add(const T& x) { vals.push_back(x), built = false; }
    void add(const std::vector<T>& v) { vals.insert(vals.end(), v.begin(), v.end()), built = false; }

    void build() {
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
        built = true;
    }
    int size() const { return (int)vals.size(); }

    // Index of x (x must have been added).
    int get(const T& x) const {
        assert(built);
        auto it = std::lower_bound(vals.begin(), vals.end(), x);
        assert(it != vals.end() && *it == x);
        return int(it - vals.begin());
    }
    // Number of distinct values < x  (works for values that were never added).
    int lower(const T& x) const { return int(std::lower_bound(vals.begin(), vals.end(), x) - vals.begin()); }
    // Number of distinct values <= x.
    int upper(const T& x) const { return int(std::upper_bound(vals.begin(), vals.end(), x) - vals.begin()); }
    const T& operator[](int i) const { return vals[i]; }

    std::vector<int> compress(const std::vector<T>& v) const {
        std::vector<int> res(v.size());
        for (size_t i = 0; i < v.size(); i++) res[i] = get(v[i]);
        return res;
    }
};
