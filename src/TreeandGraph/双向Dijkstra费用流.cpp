#include <bits/stdc++.h>

template<class T>
struct MinCostFlow {
    struct Edge {
        int from, to;
        T cap, cost, flow;
        T residual(bool rev) const { return rev ? flow : cap - flow; }
    };
    int n;
    std::vector<T> h;
    std::vector<Edge> e;
    MinCostFlow(int n = 0) : n(n), h(n) {}
    void init(int n) { *this = MinCostFlow(n); }
    void addEdge(int u, int v, T cap, T cost) {
        e.push_back({u, v, cap, cost, 0});
    }
    std::vector<Edge> edges() { return e; }

    std::pair<T, T> flow(int s, int t) {
        using P = std::pair<T, int>;
        const T inf = std::numeric_limits<T>::max();
        std::vector<int> pos(n + 1), adj(2 * e.size());
        for (auto &a : e)
            for (int v : {a.from, a.to}) ++pos[v];
        std::partial_sum(pos.begin(), pos.end(), pos.begin());
        int id = 0;
        for (auto &a : e)
            for (int v : {a.from, a.to}) adj[--pos[v]] = id++;

        T flow = 0, cost = 0;
        std::vector<std::array<int, 2>> pre(n);
        while (s != t) {
            std::vector<std::array<T, 2>> dis(n, {inf, inf});
            std::priority_queue<P, std::vector<P>, std::greater<>> q[2];
            dis[s][0] = dis[t][1] = 0;
            q[0].emplace(0, s);
            q[1].emplace(0, t);
            T best = inf;
            int mid = -1;
            while (!q[0].empty() && !q[1].empty()) {
                int b = q[0].size() > q[1].size(); // 0 正向，1 反向
                auto [d, u] = q[b].top();
                if (d >= best - q[!b].top().first) break;
                q[b].pop();
                if (d != dis[u][b]) continue;
                for (int j = pos[u]; j < pos[u + 1]; ++j) {
                    int i = adj[j] ^ b; // 偶数为原边，奇数为反向边
                    auto &a = e[i / 2];
                    if (!a.residual(i & 1)) continue;
                    int v = a.from ^ a.to ^ u;
                    T w = a.cost + h[a.from] - h[a.to];
                    T nd = d + (i & 1 ? -w : w);
                    if (nd >= best || nd >= dis[v][b]) continue;
                    dis[v][b] = nd;
                    pre[v][b] = i;
                    q[b].emplace(nd, v);
                    if (nd < best - dis[v][!b]) {
                        best = nd + dis[v][!b];
                        mid = v;
                    }
                }
            }
            if (mid < 0) break;
            T cut = q[0].empty() ? best : std::min(best, q[0].top().first);
            for (int v = 0; v < n; ++v)
                h[v] += std::min(dis[v][0], cut)
                      - std::min(dis[v][1], best - cut);

            T aug = inf;
            std::vector<int> path;
            for (int b : {0, 1}) {
                for (int v = mid; v != (b ? t : s); ) {
                    int i = pre[v][b];
                    auto &a = e[i / 2];
                    aug = std::min(aug, a.residual(i & 1));
                    path.push_back(i);
                    v ^= a.from ^ a.to;
                }
            }
            for (int i : path) e[i / 2].flow += i & 1 ? -aug : aug;
            flow += aug;
            cost += aug * (h[t] - h[s]);
        }
        return {flow, cost};
    }
};

// 可选：有负费用残量边时，先初始化势能。返回 false 表示存在负环。
template<class T>
bool initPotential(MinCostFlow<T> &g) {
    auto &h = g.h;
    h.assign(g.n, 0);
    for (int k = 1; ; ++k) {
        bool changed = false;
        auto relax = [&](int u, int v, T w) {
            if (h[v] > h[u] + w) {
                h[v] = h[u] + w;
                changed = true;
            }
        };
        for (const auto &[u, v, cap, w, f] : g.e) {
            if (f < cap) relax(u, v, w);
            if (f > 0) relax(v, u, -w);
        }
        if (!changed) return true;
        if (k == g.n) return false;
    }
}
