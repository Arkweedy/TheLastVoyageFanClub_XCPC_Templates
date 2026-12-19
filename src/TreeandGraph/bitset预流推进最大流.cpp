#include <bits/stdc++.h>
using namespace std;
template <class T, int n = 1201>
struct MaxFlow : vector<tuple<T, uint16_t, uint16_t>> {
    void addEdge(int u, int v, T w) { this->emplace_back(w, u, v); }
    T flow(int s, int t) const {
        for (T hi = this->empty() ? 0 : get<0>(ranges::max(*this));; hi = -1) {
            valarray<size_t> p(2 * n);
            iota(begin(p), end(p), 0);
            for (auto [w, u, v] : *this)
                if (w == hi && u != t) tie(p[v], p[n + u]) = pair{u, n + v};
            for (int k = 1; k < n; k *= 2) p = as_const(p)[p];
            int m = 2;
            for (int i = 0; i < n; i++)
                p[i] = i == s ? 0 : p[n + i] == n + t ? 1 : p[i] == s ? 0 : m++;
            if (m < n && 3 * m > 2 * n) continue;
            vector<T> c(m * m);
            vector<bitset<n>> g(m), h = {2, ~bitset<n>(3)};
            auto push = [&](int u, int v, T w) {
                T& z = c[u * m + v];
                g[u][v] = z += min(w, numeric_limits<T>::max() - z);
            };
            for (auto [w, u, v] : *this) push(p[u], p[v], w);
            h.resize(m);
            for (int k = 1, u, v; k; --k)
                while ((u = (g[0] & h[k])._Find_first()) < n) {
                    auto a = g[u] & h[k - 1];
                    for (v = a._Find_first(); v < n; v = a._Find_next(v)) {
                        T d = min(c[u], c[u * m + v]);
                        g[u][v] = c[u * m + v] -= d;
                        push(v, u, d);
                        push(0, v, d);
                        if (!(g[0][u] = c[u] -= d)) break;
                    }
                    if (c[u] && h[k].reset(u).any()) h[++k].set(u);
                }
            if (m == n || c[1] <= hi) return c[1];
        }
    }
};
