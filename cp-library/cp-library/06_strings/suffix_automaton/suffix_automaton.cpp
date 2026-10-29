// Suffix automaton: the smallest DFA accepting all substrings of s. O(n * ALPHA) build, <= 2n states.
//
//   SuffixAutomaton<26, 'a'> sam(s);
//   sam.contains(t)                -> is t a substring of s?
//   sam.distinct_substrings()      -> number of distinct non-empty substrings
//   sam.occurrences(t)             -> how many times t occurs in s
//   sam.longest_common_substring(t)-> {length, end position in t}
//   sam.st[v].len / link / next    -> raw states for custom DP
template <int ALPHA = 26, char BASE = 'a'>
struct SuffixAutomaton {
    struct State {
        int len = 0, link = -1;
        std::array<int, ALPHA> next;
        State() { next.fill(-1); }
    };
    std::vector<State> st;
    std::vector<long long> cnt;  // endpos size of each state (number of occurrences)
    int last = 0;

    explicit SuffixAutomaton(const std::string& s = "") {
        st.reserve(2 * s.size() + 2);
        st.emplace_back();
        cnt.push_back(0);
        for (char ch : s) extend(ch - BASE);
        compute_counts();
    }

    void extend(int c) {
        int cur = (int)st.size();
        st.emplace_back();
        cnt.push_back(1);
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) st[p].next[c] = cur, p = st[p].link;
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {  // split q: clone keeps the shorter strings
                int clone = (int)st.size();
                st.push_back(st[q]);
                cnt.push_back(0);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) st[p].next[c] = clone, p = st[p].link;
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    void compute_counts() {  // call again if you extend() manually afterwards
        int n = (int)st.size(), maxlen = 0;
        for (auto& x : st) maxlen = std::max(maxlen, x.len);
        std::vector<int> bucket(maxlen + 1, 0), order(n);
        for (auto& x : st) bucket[x.len]++;
        for (int i = 1; i <= maxlen; i++) bucket[i] += bucket[i - 1];
        for (int v = n - 1; v >= 0; v--) order[--bucket[st[v].len]] = v;
        occ = cnt;
        for (int i = n - 1; i > 0; i--) occ[st[order[i]].link] += occ[order[i]];
    }

    bool contains(const std::string& t) const { return walk(t) != -1; }

    long long occurrences(const std::string& t) const {
        int v = walk(t);
        return v == -1 ? 0 : occ[v];
    }

    long long distinct_substrings() const {
        long long total = 0;
        for (size_t v = 1; v < st.size(); v++) total += st[v].len - st[st[v].link].len;
        return total;
    }

    std::pair<int, int> longest_common_substring(const std::string& t) const {
        int v = 0, l = 0, best = 0, best_end = 0;
        for (int i = 0; i < (int)t.size(); i++) {
            int c = t[i] - BASE;
            while (v && st[v].next[c] == -1) v = st[v].link, l = st[v].len;
            if (st[v].next[c] != -1) v = st[v].next[c], l++;
            if (l > best) best = l, best_end = i + 1;
        }
        return {best, best_end};
    }

    std::vector<long long> occ;

private:
    int walk(const std::string& t) const {
        int v = 0;
        for (char ch : t) {
            v = st[v].next[ch - BASE];
            if (v == -1) return -1;
        }
        return v;
    }
};
