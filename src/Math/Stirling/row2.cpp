poly stirling2Row(int n) {
    comb.init(n);
    poly a(n + 1), b(n + 1);
    for (int i = 0; i <= n; i++) {
        int v = comb.invfac(i);
        a[i] = 1LL * power(i, n) * v % P;
        b[i] = (i & 1) ? P - v : v;
    }
    return (a * b).trunc(n + 1);
}
