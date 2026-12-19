// type = 1: unsigned first kind, 2: second kind
poly stirlingCol(int N, int k, int type) {
    poly ans(N + 1);
    if (k > N) return ans;
    if (!k) {
        ans[0] = 1;
        return ans;
    }
    comb.init(N);
    int m = N - k + 1;
    poly f(m);
    for (int i = 0; i < m; i++)
        f[i] = type == 1 ? comb.inv(i + 1) : comb.invfac(i + 1);
    poly g = (f.log(m) * k).exp(m) * comb.invfac(k);
    for (int n = k; n <= N; n++)
        ans[n] = 1LL * comb.fac(n) * g[n - k] % P;
    return ans;
}
