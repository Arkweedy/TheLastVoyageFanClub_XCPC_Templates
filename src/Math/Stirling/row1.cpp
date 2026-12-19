// [x^k] x(x+1)...(x+n-1)
poly stirling1Row(int n) {
    if (!n) return {1};
    int m = n / 2;
    poly f = stirling1Row(m);
    f = f * taylorShift(f, m);
    if (n & 1) f *= poly{n - 1, 1};
    return f;
}
