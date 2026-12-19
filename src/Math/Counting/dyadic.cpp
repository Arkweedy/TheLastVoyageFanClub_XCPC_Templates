int dyadicCount(int n, int k) {  // n >= 0
    if (k < 0 || k > n) return 0;
    std::vector<int> f(n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = i; j; --j)
            f[j] = (f[j - 1] + (j * 2 <= i ? f[j * 2] : 0)) % 998244353;
        f[0] = 0;
    }
    return f[k];
}
