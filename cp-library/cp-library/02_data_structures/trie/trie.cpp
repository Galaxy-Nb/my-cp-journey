// Trie (prefix tree) over a fixed alphabet. Default: lowercase 'a'..'z'.
//
//   Trie<> t;  t.insert("abc");  t.count("abc");  t.count_prefix("ab");  t.erase("abc");
//   Trie<10, '0'> digits;   Trie<2, '0'> binary_strings;

template <int ALPHA = 26, char BASE = 'a'>
struct Trie {
    struct Node {
        std::array<int, ALPHA> next;
        int pass = 0;  // how many inserted words go through this node (= words with this prefix)
        int end = 0;   // how many inserted words end exactly here
        Node() { next.fill(-1); }
    };
    std::vector<Node> nodes;

    Trie() { nodes.emplace_back(); }

    void insert(const std::string& s, int times = 1) {
        int v = 0;
        nodes[v].pass += times;
        for (char ch : s) {
            int c = ch - BASE;
            if (nodes[v].next[c] == -1) {
                nodes[v].next[c] = (int)nodes.size();
                nodes.emplace_back();
            }
            v = nodes[v].next[c];
            nodes[v].pass += times;
        }
        nodes[v].end += times;
    }

    // Node reached by s, or -1.
    int walk(const std::string& s) const {
        int v = 0;
        for (char ch : s) {
            v = nodes[v].next[ch - BASE];
            if (v == -1) return -1;
        }
        return v;
    }
    int count(const std::string& s) const {
        int v = walk(s);
        return v == -1 ? 0 : nodes[v].end;
    }
    int count_prefix(const std::string& p) const {
        int v = walk(p);
        return v == -1 ? 0 : nodes[v].pass;
    }
    // Removes one copy of s. Returns false if s is not present.
    bool erase(const std::string& s) {
        if (count(s) == 0) return false;
        int v = 0;
        nodes[v].pass--;
        for (char ch : s) {
            v = nodes[v].next[ch - BASE];
            nodes[v].pass--;
        }
        nodes[v].end--;
        return true;
    }
    int size() const { return nodes[0].pass; }
};
