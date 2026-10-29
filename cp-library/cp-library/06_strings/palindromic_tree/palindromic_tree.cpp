// Palindromic tree (eertree): one node per DISTINCT palindromic substring. O(n * ALPHA) memory, O(n) time.
//
//   PalindromicTree<26, 'a'> pt(s);         // or pt.add(ch) one character at a time
//   pt.distinct()                           -> number of distinct palindromic substrings
//   pt.node[v].len, .link (longest proper palindromic suffix), .next[c]
//   pt.ends_here[i]                         -> number of palindromes ending at position i
//   pt.occurrences()                        -> occ[v] = how many times palindrome v occurs in s
//   Node 0: length -1 (imaginary root), node 1: length 0 (empty string).
template <int ALPHA = 26, char BASE = 'a'>
struct PalindromicTree {
    struct Node {
        int len, link, depth = 0;  // depth = number of palindromic suffixes of this palindrome
        std::array<int, ALPHA> next;
        long long count = 0;       // times this node was the longest palindromic suffix
        Node(int l, int lk) : len(l), link(lk) { next.fill(0); }
    };
    std::vector<Node> node;
    std::string s;
    std::vector<int> ends_here;
    int last = 1;

    explicit PalindromicTree(const std::string& str = "") {
        node.emplace_back(-1, 0);
        node.emplace_back(0, 0);
        for (char ch : str) add(ch);
    }

    int add(char ch) {
        s.push_back(ch);
        int i = (int)s.size() - 1, c = ch - BASE;
        int v = find_suffix(last, i);
        if (!node[v].next[c]) {
            int w = find_suffix(node[v].link, i);
            int link = node[v].len == -1 ? 1 : node[w].next[c];
            node.emplace_back(node[v].len + 2, link);
            node.back().depth = node[link].depth + 1;
            node[v].next[c] = (int)node.size() - 1;
        }
        last = node[v].next[c];
        node[last].count++;
        ends_here.push_back(node[last].depth);
        return last;
    }

    int distinct() const { return (int)node.size() - 2; }

    std::vector<long long> occurrences() const {
        std::vector<long long> occ(node.size());
        for (size_t v = 0; v < node.size(); v++) occ[v] = node[v].count;
        for (int v = (int)node.size() - 1; v >= 2; v--) occ[node[v].link] += occ[v];  // links point to earlier nodes
        return occ;
    }

private:
    int find_suffix(int v, int i) const {
        while (true) {
            int j = i - 1 - node[v].len;
            if (j >= 0 && s[j] == s[i]) return v;
            if (node[v].len == -1) return v;  // root -1 always matches (single character)
            v = node[v].link;
        }
    }
};
