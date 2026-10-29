// Mo's algorithm: answer many OFFLINE range queries [l, r) in O((n + q) * sqrt(n)) "add/remove" steps.
//
//   mo_run(n, queries,
//          add_left,  add_right,      // element i enters the window (from the left / right side)
//          remove_left, remove_right, // element i leaves the window
//          answer);                   // answer(qi): window is now exactly queries[qi]
//
//   If adding/removing does not care about the side, use mo_run_simple(n, queries, add, remove, answer).

template <class AddL, class AddR, class RemL, class RemR, class Answer>
void mo_run(int n, const std::vector<std::pair<int, int>>& queries, AddL add_left, AddR add_right,
            RemL remove_left, RemR remove_right, Answer answer) {
    int q = (int)queries.size();
    if (q == 0) return;
    int block = std::max(1, (int)(n / std::max(1.0, std::sqrt((double)q))));
    std::vector<int> order(q);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        int ba = queries[a].first / block, bb = queries[b].first / block;
        if (ba != bb) return ba < bb;
        return (ba & 1) ? queries[a].second > queries[b].second : queries[a].second < queries[b].second;
    });
    int l = 0, r = 0;  // current window [l, r), empty
    for (int qi : order) {
        auto [ql, qr] = queries[qi];
        while (l > ql) add_left(--l);
        while (r < qr) add_right(r++);
        while (l < ql) remove_left(l++);
        while (r > qr) remove_right(--r);
        answer(qi);
    }
}

template <class Add, class Remove, class Answer>
void mo_run_simple(int n, const std::vector<std::pair<int, int>>& queries, Add add, Remove remove, Answer answer) {
    mo_run(n, queries, add, add, remove, remove, answer);
}
