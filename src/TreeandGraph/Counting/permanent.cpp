// 0 <= n < 31. Traverse subsets in Gray code order.
int permanent(const vector<vector<int>> &a) {
    int n = a.size(), ans = 0;
    vector<int> s(n);
    for (int i = 0; i < (1 << n); i++) {
        if (i) {
            int j = __builtin_ctz(i);
            bool add = ((i ^ (i >> 1)) >> j) & 1;
            for (int r = 0; r < n; r++) {
                int v = a[r][j];
                s[r] = (s[r] + (add ? v : P - v)) % P;
            }
        }
        int t = 1;
        for (int v : s) t = 1LL * t * v % P;
        ans = (ans + (((n ^ i) & 1) ? P - t : t)) % P;
    }
    return ans;
}
