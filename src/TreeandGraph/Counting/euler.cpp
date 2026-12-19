// Directed, distinct arcs. Count linear trails from s to t.
int eulerWays(int n, const vector<pair<int, int>> &e, int s, int t) {
    if (e.empty()) return s == t;
    vector<int> in(n), out(n), roots{t};
    vector<array<int, 3>> arcs;
    for (auto [u, v] : e) {
        out[u]++, in[v]++;
        arcs.push_back({u, v, 1});
    }
    if (!out[s] || !in[t]) return 0;
    int ans = 1;
    for (int v = 0; v < n; v++) {
        if (out[v] - in[v] != (v == s) - (v == t)) return 0;
        if (!out[v] && !in[v]) {
            roots.push_back(v);
            continue;
        }
        int k = out[v] - 1 + (v == t);
        ans = 1LL * ans * comb.fac(k) % P;
    }
    return 1LL * ans * rootedForest(n, arcs, roots) % P;
}
