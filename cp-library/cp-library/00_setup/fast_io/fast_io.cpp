// Fast buffered input/output for competitive programming.
// Usage:  int n; fio::read(n);  fio::print(a, b, c);  fio::println(x);
// Do NOT mix with cin/cout/scanf/printf in the same program.

namespace fio {

inline constexpr int BUF_SIZE = 1 << 16;
inline char in_buf[BUF_SIZE];
inline int in_pos = 0, in_len = 0;
inline char out_buf[BUF_SIZE];
inline int out_pos = 0;
inline int float_precision = 10;

inline int get_char() {
    if (in_pos == in_len) {
        in_len = (int)std::fread(in_buf, 1, BUF_SIZE, stdin);
        in_pos = 0;
        if (in_len <= 0) return -1;
    }
    return in_buf[in_pos++];
}

inline void flush() {
    std::fwrite(out_buf, 1, out_pos, stdout);
    out_pos = 0;
    std::fflush(stdout);
}

inline void put_char(char c) {
    if (out_pos == BUF_SIZE) flush();
    out_buf[out_pos++] = c;
}

struct AutoFlush { ~AutoFlush() { flush(); } };
inline AutoFlush auto_flush_on_exit;

inline int skip_spaces() {
    int c = get_char();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = get_char();
    return c;
}

template <class T>
inline constexpr bool is_int_v = std::is_integral_v<T> || std::is_same_v<T, __int128> ||
                                 std::is_same_v<T, unsigned __int128>;

template <class T>
bool read_one(T& x) {
    if constexpr (std::is_same_v<T, char>) {
        int c = skip_spaces();
        if (c == -1) return false;
        x = (char)c;
    } else if constexpr (is_int_v<T>) {
        int c = skip_spaces();
        if (c == -1) return false;
        bool neg = false;
        if (c == '-') neg = true, c = get_char();
        T v = 0;
        while (c >= '0' && c <= '9') v = v * 10 + (c - '0'), c = get_char();
        x = neg ? -v : v;
    } else if constexpr (std::is_floating_point_v<T>) {
        std::string s;
        if (!read_one(s)) return false;
        x = (T)std::strtold(s.c_str(), nullptr);
    } else if constexpr (std::is_same_v<T, std::string>) {
        int c = skip_spaces();
        if (c == -1) return false;
        x.clear();
        while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') x.push_back((char)c), c = get_char();
    } else {
        for (auto& e : x) if (!read_one(e)) return false;
    }
    return true;
}

template <class... Ts>
bool read(Ts&... xs) { return (read_one(xs) && ...); }

inline bool read_line(std::string& s) {
    s.clear();
    int c = get_char();
    if (c == -1) return false;
    while (c != -1 && c != '\n') { if (c != '\r') s.push_back((char)c); c = get_char(); }
    return true;
}

template <class T>
void write_one(const T& x) {
    if constexpr (std::is_same_v<T, char>) {
        put_char(x);
    } else if constexpr (std::is_same_v<T, bool>) {
        put_char(x ? '1' : '0');
    } else if constexpr (is_int_v<T>) {
        char tmp[45];
        int len = 0;
        T v = x;
        bool neg = false;
        if constexpr (std::is_signed_v<T> || std::is_same_v<T, __int128>) {
            if (v < 0) neg = true;
        }
        do {
            int d = (int)(v % 10);
            if (d < 0) d = -d;
            tmp[len++] = (char)('0' + d);
            v /= 10;
        } while (v != 0);
        if (neg) put_char('-');
        while (len) put_char(tmp[--len]);
    } else if constexpr (std::is_floating_point_v<T>) {
        char tmp[64];
        int len = std::snprintf(tmp, sizeof(tmp), "%.*Lf", float_precision, (long double)x);
        for (int i = 0; i < len; i++) put_char(tmp[i]);
    } else if constexpr (std::is_same_v<T, std::string>) {
        for (char c : x) put_char(c);
    } else if constexpr (std::is_convertible_v<T, const char*>) {
        for (const char* p = x; *p; ++p) put_char(*p);
    } else {
        bool first = true;
        for (const auto& e : x) {
            if (!first) put_char(' ');
            write_one(e);
            first = false;
        }
    }
}

template <class T, class... Ts>
void print(const T& x, const Ts&... xs) {
    write_one(x);
    ((put_char(' '), write_one(xs)), ...);
}

inline void println() { put_char('\n'); }

template <class T, class... Ts>
void println(const T& x, const Ts&... xs) {
    print(x, xs...);
    put_char('\n');
}

}  // namespace fio
