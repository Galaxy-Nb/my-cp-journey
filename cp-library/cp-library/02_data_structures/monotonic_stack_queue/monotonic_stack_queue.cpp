// Monotonic stack (nearest "better" element to the left / right)
// and monotonic queue (sliding-window minimum / maximum).

// For each i: the largest j < i with better(a[j], a[i]) == true, or -1.
// better = std::less<T>()        -> previous strictly smaller element
// better = std::less_equal<T>()  -> previous smaller-or-equal element
// better = std::greater<T>()     -> previous strictly greater element
template <class T, class Better = std::less<T>>
std::vector<int> previous_better(const std::vector<T>& a, Better better = Better()) {
    int n = (int)a.size();
    std::vector<int> res(n), st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && !better(a[st.back()], a[i])) st.pop_back();
        res[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    return res;
}

// For each i: the smallest j > i with better(a[j], a[i]) == true, or n.
template <class T, class Better = std::less<T>>
std::vector<int> next_better(const std::vector<T>& a, Better better = Better()) {
    int n = (int)a.size();
    std::vector<int> res(n), st;
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && !better(a[st.back()], a[i])) st.pop_back();
        res[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    return res;
}

// FIFO queue that can report its best element (min by default) in O(1).
// MonotonicQueue<int> q;                       -> minimum
// MonotonicQueue<int, std::greater<int>> q;    -> maximum
template <class T, class Cmp = std::less<T>>
struct MonotonicQueue {
    std::deque<std::pair<T, long long>> dq;  // (value, id); values are "increasing" w.r.t. Cmp
    long long head = 0, tail = 0;            // ids of the oldest and next elements
    Cmp cmp;

    explicit MonotonicQueue(Cmp c = Cmp()) : cmp(c) {}

    void push(const T& x) {
        while (!dq.empty() && !cmp(dq.back().first, x)) dq.pop_back();
        dq.emplace_back(x, tail++);
    }
    // Removes the oldest element.
    void pop() {
        if (!dq.empty() && dq.front().second == head) dq.pop_front();
        head++;
    }
    const T& best() const { return dq.front().first; }
    long long size() const { return tail - head; }
    bool empty() const { return head == tail; }
};

// best value in every window of length k: result[i] = best of a[i..i+k).
template <class T, class Cmp = std::less<T>>
std::vector<T> sliding_window(const std::vector<T>& a, int k, Cmp cmp = Cmp()) {
    MonotonicQueue<T, Cmp> q(cmp);
    std::vector<T> res;
    for (int i = 0; i < (int)a.size(); i++) {
        q.push(a[i]);
        if (q.size() > k) q.pop();
        if (i >= k - 1) res.push_back(q.best());
    }
    return res;
}
