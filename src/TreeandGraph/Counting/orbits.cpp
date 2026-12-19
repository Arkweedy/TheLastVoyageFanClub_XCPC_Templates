// q states per unordered pair, including absence
int unlabelledGraphs(int n, int q = 2) {
    comb.init(n);
    vector<int> a, cnt(n + 1);
    int ans = 0;
    auto dfs = [&](auto &&self, int left, int lo,
                   int orbits, int weight) -> void {
        if (!left) {
            ans = (ans + 1LL * weight * power(q, orbits)) % P;
            return;
        }
        for (int d = lo; d <= left; d++) {
            int add = d / 2;
            for (int e : a) add += gcd(d, e);
            a.push_back(d);
            int w = 1LL * weight * comb.inv(d) % P;
            w = 1LL * w * comb.inv(++cnt[d]) % P;
            self(self, left - d, d, orbits + add, w);
            --cnt[d];
            a.pop_back();
        }
    };
    dfs(dfs, n, 1, 0, 1);
    return ans;
}
