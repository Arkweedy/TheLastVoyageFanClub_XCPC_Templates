#include <bits/stdc++.h>

struct Frac {
    using ll = long long;
    using W = __int128_t;
    ll p, q;  // p/q，q > 0，零统一为 0/1

    Frac(ll n = 0) : p(n), q(1) {}
    Frac(W n, W d) {
        assert(d != 0);
        if (d < 0) n = -n, d = -d;
        W a = n < 0 ? -n : n, b = d;
        while (b) {
            W r = a % b;
            a = b;
            b = r;
        }
        n /= a;
        d /= a;
        assert(LLONG_MIN <= n && n <= LLONG_MAX && d <= LLONG_MAX);
        p = (ll)n;
        q = (ll)d;
    }

    Frac operator-() const { return {-W(p), q}; }
    friend Frac operator+(Frac a, Frac b) {
        return {W(a.p) * b.q + W(b.p) * a.q, W(a.q) * b.q};
    }
    friend Frac operator-(Frac a, Frac b) {
        return {W(a.p) * b.q - W(b.p) * a.q, W(a.q) * b.q};
    }
    friend Frac operator*(Frac a, Frac b) {
        return {W(a.p) * b.p, W(a.q) * b.q};
    }
    friend Frac operator/(Frac a, Frac b) {
        return {W(a.p) * b.q, W(a.q) * b.p};
    }

    friend bool operator==(Frac, Frac) = default;
    friend auto operator<=>(Frac a, Frac b) {
        return W(a.p) * b.q <=> W(b.p) * a.q;
    }
    explicit operator long double() const { return (long double)p / q; }
};
