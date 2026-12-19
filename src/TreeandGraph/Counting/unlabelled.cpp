// [0..n], nonempty rooted / free trees
pair<poly, poly> unlabelledTrees(int n) {
    comb.init(max(n, 2));
    poly r{0};
    for (int k = 1; k <= n; k *= 2) {
        int m = min(2 * k, n + 1);
        poly b = r.trunc(m);
        for (int j = 2; j < m; j++)
            for (int i = 1; i * j < m; i++)
                b[i * j] = (b[i * j] + 1LL * r[i] * comb.inv(j)) % P;
        poly h = b.exp(m - 1).shift(1);
        poly d = (poly{1} - h).inv(m);
        r = (r + (h - r) * d).trunc(m);
    }
    poly sq(n + 1);
    for (int i = 1; i * 2 <= n; i++) sq[i * 2] = r[i];
    poly u = r - ((r * r).trunc(n + 1) - sq) / 2;
    return {r, u};
}
