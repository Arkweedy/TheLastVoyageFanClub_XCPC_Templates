using GCMatrix = vector<vector<int>>;
int graphDet(GCMatrix a) {
    int n = a.size(), ans = 1;
    for (int i = 0; i < n; i++) {
        int p = i;
        while (p < n && !a[p][i]) p++;
        if (p == n) return 0;
        if (p != i) swap(a[p], a[i]), ans = P - ans;
        ans = 1LL * ans * a[i][i] % P;
        int r = power(a[i][i], P - 2);
        for (int j = i + 1; j < n; j++) {
            int t = 1LL * a[j][i] * r % P;
            for (int k = i; k < n; k++)
                a[j][k] = (a[j][k] + P - 1LL * t * a[i][k] % P) % P;
        }
    }
    return ans;
}
// Each arc points towards its root. Add both arcs for an edge.
int rootedForest(int n, const vector<array<int, 3>> &arcs,
                 const vector<int> &roots) {
    vector<int> id(n);
    for (int x : roots) id[x] = -1;
    int m = 0;
    for (int &x : id) if (x != -1) x = m++;
    GCMatrix a(m, vector<int>(m));
    for (auto [u, v, w] : arcs) {
        int i = id[u], j = id[v];
        if (i < 0 || i == j) continue;
        a[i][i] = (a[i][i] + w) % P;
        if (j >= 0) a[i][j] = (a[i][j] + P - w) % P;
    }
    return graphDet(a);
}
