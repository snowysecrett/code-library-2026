/*
computes $\sum_{i=0}^{n-1}\left\lfloor\frac{ai+b}{m}\right\rfloor}$
in $O(\log m)$ time
*/

using i128 = __int128_t;

i128 floor_sum(i128 n, i128 m, i128 a, i128 b) {
    i128 ans = 0;

    while (true) {
        ans += n * (n - 1) / 2 * (a / m);
        ans += n * (b / m);
        a %= m;
        b %= m;

        i128 y = a * n + b;
        if (y < m) return ans;

        n = y / m;
        b = y % m;
        std::swap(m, a);
    }
}
