std::optional<std::string> kthBracket(int n, long long k) {
    if (n < 0 || k <= 0) return std::nullopt;
    std::vector d(2 * n + 1, std::vector<long long>(n + 2));
    d[0][0] = 1;
    for (int r = 1; r <= 2 * n; ++r) {
        for (int h = 0; h <= n; ++h) {
            auto l = d[r - 1][h + 1];
            auto b = h ? d[r - 1][h - 1] : 0LL;
            d[r][h] = l + std::min(k - l, b);
        }
    }
    if (d[2 * n][0] < k) return std::nullopt;
    std::string s;
    int h = 0;
    for (int r = 2 * n; r; --r) {
        auto l = d[r - 1][h + 1];
        if (k <= l) s += '(', ++h;
        else s += ')', --h, k -= l;
    }
    return s;
}
