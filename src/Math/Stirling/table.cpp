// type = 1: unsigned first kind, 2: second kind
vector<vector<int>> stirlingTable(int N, int type) {
    vector<vector<int>> f(N + 1, vector<int>(N + 1));
    f[0][0] = 1;
    for (int n = 1; n <= N; n++) {
        for (int k = 1; k <= n; k++) {
            int w = type == 1 ? n - 1 : k;
            f[n][k] = (f[n - 1][k - 1] + 1LL * w * f[n - 1][k]) % P;
        }
    }
    return f;
}
