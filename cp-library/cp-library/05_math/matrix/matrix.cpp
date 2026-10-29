// Square / rectangular matrices with fast exponentiation (linear recurrences in O(k^3 log n)).
//
//   using mint = ModInt<1000000007>;
//   Matrix<mint> M(2, 2);  M[0][0] = 1; M[0][1] = 1; M[1][0] = 1;      // Fibonacci matrix
//   Matrix<mint> P = M.pow(n);   // P[0][1] = F(n)
//   A * B, A + B, Matrix<T>::identity(k), A * vector
// T: any type with +, *, and T(0), T(1)  (long long with overflow care, ModInt, double, ...).
template <class T>
struct Matrix {
    int n, m;
    std::vector<std::vector<T>> a;

    Matrix(int n_, int m_, T fill = T(0)) : n(n_), m(m_), a(n_, std::vector<T>(m_, fill)) {}
    explicit Matrix(const std::vector<std::vector<T>>& v) : n((int)v.size()), m(v.empty() ? 0 : (int)v[0].size()), a(v) {}

    static Matrix identity(int k) {
        Matrix I(k, k);
        for (int i = 0; i < k; i++) I[i][i] = T(1);
        return I;
    }
    std::vector<T>& operator[](int i) { return a[i]; }
    const std::vector<T>& operator[](int i) const { return a[i]; }

    Matrix operator*(const Matrix& b) const {
        Matrix c(n, b.m);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < m; k++) {  // i-k-j order: cache friendly
                if (a[i][k] == T(0)) continue;
                for (int j = 0; j < b.m; j++) c[i][j] = c[i][j] + a[i][k] * b[k][j];
            }
        return c;
    }
    std::vector<T> operator*(const std::vector<T>& v) const {
        std::vector<T> r(n, T(0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) r[i] = r[i] + a[i][j] * v[j];
        return r;
    }
    Matrix operator+(const Matrix& b) const {
        Matrix c(n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) c[i][j] = a[i][j] + b[i][j];
        return c;
    }
    Matrix pow(long long e) const {
        Matrix base = *this, res = identity(n);
        for (; e > 0; e >>= 1, base = base * base)
            if (e & 1) res = res * base;
        return res;
    }
};
