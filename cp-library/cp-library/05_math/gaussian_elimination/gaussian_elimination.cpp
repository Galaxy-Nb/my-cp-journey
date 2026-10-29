// Gaussian elimination: solve A x = b (n equations, m unknowns). O(n * m * min(n, m)).
// T = double / long double (uses EPS and partial pivoting) or ModInt (exact).
//
//   auto [status, x] = gauss<double>(A, b);   // status: 0 = no solution, 1 = unique, 2 = infinitely many
//   (for status 2, x is one valid solution with free variables set to 0)
//   determinant(A), rank_of(A)
//   gauss_xor(rows, m)  -> system over GF(2) with bitset rows (last column = right-hand side)
template <class T>
bool gauss_is_zero(const T& x) {
    if constexpr (std::is_floating_point_v<T>) return std::abs(x) < T(1e-9);
    else return x == T(0);
}

template <class T>
std::pair<int, std::vector<T>> gauss(std::vector<std::vector<T>> A, std::vector<T> b) {
    int n = (int)A.size(), m = n ? (int)A[0].size() : 0;
    for (int i = 0; i < n; i++) A[i].push_back(b[i]);  // augmented matrix
    std::vector<int> where(m, -1);                     // where[col] = row holding that pivot
    int row = 0;
    for (int col = 0; col < m && row < n; col++) {
        int sel = row;
        for (int i = row; i < n; i++) {
            if constexpr (std::is_floating_point_v<T>) {
                if (std::abs(A[i][col]) > std::abs(A[sel][col])) sel = i;  // biggest pivot = most stable
            } else if (!gauss_is_zero(A[i][col])) {
                sel = i;
                break;
            }
        }
        if (gauss_is_zero(A[sel][col])) continue;
        std::swap(A[sel], A[row]);
        where[col] = row;
        T inv = T(1) / A[row][col];
        for (int j = col; j <= m; j++) A[row][j] = A[row][j] * inv;
        for (int i = 0; i < n; i++)
            if (i != row && !gauss_is_zero(A[i][col])) {
                T f = A[i][col];
                for (int j = col; j <= m; j++) A[i][j] = A[i][j] - f * A[row][j];
            }
        row++;
    }
    std::vector<T> x(m, T(0));
    for (int col = 0; col < m; col++)
        if (where[col] != -1) x[col] = A[where[col]][m];
    for (int i = 0; i < n; i++) {  // check every equation
        T s = T(0);
        for (int j = 0; j < m; j++) s = s + A[i][j] * x[j];
        if (!gauss_is_zero(s - A[i][m])) return {0, {}};
    }
    for (int col = 0; col < m; col++)
        if (where[col] == -1) return {2, x};
    return {1, x};
}

template <class T>
T determinant(std::vector<std::vector<T>> A) {
    int n = (int)A.size();
    T det = T(1);
    for (int col = 0; col < n; col++) {
        int sel = col;
        for (int i = col; i < n; i++) {
            if constexpr (std::is_floating_point_v<T>) {
                if (std::abs(A[i][col]) > std::abs(A[sel][col])) sel = i;
            } else if (!gauss_is_zero(A[i][col])) {
                sel = i;
                break;
            }
        }
        if (gauss_is_zero(A[sel][col])) return T(0);
        if (sel != col) std::swap(A[sel], A[col]), det = T(0) - det;
        det = det * A[col][col];
        T inv = T(1) / A[col][col];
        for (int i = col + 1; i < n; i++) {
            T f = A[i][col] * inv;
            for (int j = col; j < n; j++) A[i][j] = A[i][j] - f * A[col][j];
        }
    }
    return det;
}

template <class T>
int rank_of(std::vector<std::vector<T>> A) {
    int n = (int)A.size(), m = n ? (int)A[0].size() : 0, row = 0;
    for (int col = 0; col < m && row < n; col++) {
        int sel = -1;
        for (int i = row; i < n; i++)
            if (!gauss_is_zero(A[i][col])) { sel = i; break; }
        if (sel == -1) continue;
        std::swap(A[sel], A[row]);
        for (int i = row + 1; i < n; i++) {
            T f = A[i][col] / A[row][col];
            for (int j = col; j < m; j++) A[i][j] = A[i][j] - f * A[row][j];
        }
        row++;
    }
    return row;
}

// GF(2) system: each row is a bitset of m coefficients plus bit m = right-hand side.
// Returns {status, x} with the same status meaning as gauss(). MAXB must be > m.
template <size_t MAXB>
std::pair<int, std::bitset<MAXB>> gauss_xor(std::vector<std::bitset<MAXB>> rows, int m) {
    int n = (int)rows.size(), row = 0;
    std::vector<int> where(m, -1);
    for (int col = 0; col < m && row < n; col++) {
        for (int i = row; i < n; i++)
            if (rows[i][col]) { std::swap(rows[i], rows[row]); break; }
        if (!rows[row][col]) continue;
        where[col] = row;
        for (int i = 0; i < n; i++)
            if (i != row && rows[i][col]) rows[i] ^= rows[row];  // whole-row XOR: 64 columns per machine op
        row++;
    }
    std::bitset<MAXB> x;
    for (int col = 0; col < m; col++)
        if (where[col] != -1) x[col] = rows[where[col]][m];
    for (int i = row; i < n; i++)
        if (rows[i][m]) return {0, {}};
    for (int col = 0; col < m; col++)
        if (where[col] == -1) return {2, x};
    return {1, x};
}
