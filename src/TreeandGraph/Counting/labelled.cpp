// Each array returns counts, not EGF coefficients.
struct GraphCounts {
    poly connected, dag, strong, bipartite;
};
GraphCounts graphCounts(int n) {
    int m = n + 1;
    comb.init(n);
    poly q(m), a(m), b(m), d(m);
    int t = 1, s = 1, v = 1, w = 1, half = (P + 1) / 2;
    for (int i = 0; i <= n; i++) {
        q[i] = t;
        a[i] = 1LL * t * comb.invfac(i) % P;
        b[i] = 1LL * v * comb.invfac(i) % P;
        d[i] = (i & 1) ? P - b[i] : b[i];
        t = 1LL * t * s % P;
        s = 2 * s % P;
        v = 1LL * v * w % P;
        w = 1LL * w * half % P;
    }
    auto restore = [&](poly f) {
        for (int i = 0; i <= n; i++)
            f[i] = 1LL * f[i] * q[i] % P;
        return f;
    };
    auto count = [&](poly f) {
        for (int i = 0; i <= n; i++)
            f[i] = 1LL * f[i] * comb.fac(i) % P;
        return f;
    };
    poly two = restore((b * b).trunc(m));
    return {count(a.log(m)), count(restore(d.inv(m))),
            count(-restore(a.inv(m)).log(m)),
            count((two.log(m) * half).exp(m))};
}
