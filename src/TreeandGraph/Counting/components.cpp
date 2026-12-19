// g[0] = 1. f[S] counts a single component on S.
vector<int> connectedPart(const vector<int> &g) {
    vector<int> f(g.size());
    for (int s = 1; s < (int)g.size(); s++) {
        int a = s & -s, x = s ^ a;
        f[s] = g[s];
        for (int u = x; u; u = (u - 1) & x)
            f[s] = (f[s] + P - 1LL * f[s ^ u] * g[u] % P) % P;
    }
    return f;
}
