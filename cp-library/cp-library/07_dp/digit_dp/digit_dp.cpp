// Generic digit DP: count numbers x in [0, N] (N given as a decimal string) whose digits satisfy a rule
// that can be checked with a small "state" while reading the digits left to right.
//
//   count = digit_dp<long long>(N, S, init_state, step, accept);
//     S                         : number of possible states (states are 0..S-1)
//     step(state, digit, started) -> next state, or -1 to reject this number
//                                  started == false while we are still in leading zeros
//     accept(state, started)    -> does a finished number with this state count?
//
//   Count in [L, R]:  digit_dp(R) - digit_dp(L - 1)   (use decrement_string for L - 1).
//
// Example: numbers in [0, N] with digit sum divisible by k
//   digit_dp<long long>(N, k, 0, [&](int s, int d, bool) { return (s + d) % k; },
//                       [&](int s, bool) { return s == 0; });
template <class T, class Step, class Accept>
T digit_dp(const std::string& N, int S, int init_state, Step step, Accept accept) {
    int len = (int)N.size();
    // dp[state][started] for "already strictly below N" numbers; tight path is followed separately.
    std::vector<std::array<T, 2>> loose(S, {T(0), T(0)}), next(S);
    int tight_state = init_state;
    bool tight_started = false, tight_alive = true;
    for (int pos = 0; pos < len; pos++) {
        for (auto& x : next) x = {T(0), T(0)};
        for (int s = 0; s < S; s++)
            for (int st = 0; st < 2; st++) {
                if (loose[s][st] == T(0)) continue;
                for (int d = 0; d <= 9; d++) {
                    bool ns = st || d != 0;
                    int t = ns ? step(s, d, true) : s;
                    if (t >= 0) next[t][ns] = next[t][ns] + loose[s][st];
                }
            }
        if (tight_alive) {
            int lim = N[pos] - '0';
            for (int d = 0; d < lim; d++) {  // go below N at this position
                bool ns = tight_started || d != 0;
                int t = ns ? step(tight_state, d, true) : tight_state;
                if (t >= 0) next[t][ns] = next[t][ns] + T(1);
            }
            bool ns = tight_started || lim != 0;
            int t = ns ? step(tight_state, lim, true) : tight_state;
            if (t < 0) tight_alive = false;
            else tight_state = t, tight_started = ns;
        }
        loose.swap(next);
    }
    T total = T(0);
    for (int s = 0; s < S; s++)
        for (int st = 0; st < 2; st++)
            if (loose[s][st] != T(0) && accept(s, st)) total = total + loose[s][st];
    if (tight_alive && accept(tight_state, tight_started)) total = total + T(1);
    return total;
}

// "1000" -> "999", "1" -> "0", "0" -> "-1" (caller should treat "-1" as an empty range).
inline std::string decrement_string(std::string s) {
    if (s == "0") return "-1";
    int i = (int)s.size() - 1;
    while (s[i] == '0') s[i--] = '9';
    s[i]--;
    if (s[0] == '0' && s.size() > 1) s.erase(s.begin());
    return s;
}
