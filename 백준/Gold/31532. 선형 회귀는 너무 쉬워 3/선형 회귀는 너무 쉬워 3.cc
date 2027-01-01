#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

using ld = long double;

int n;
ld b, c0 = 0, c1 = 0, c2 = 0, c3 = 0;
vector<pll> v;

ld f(ld a) {
    return c3 * a * a * a + 3 * c2 * a * a + 3 * c1 * a + c0;
}

int main() {
    FASTIO;
    cin >> n >> b;
    v.reserve(n);
    for (int i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        v.emplace_back(x, y);
    }
    ld l = LINF, r = -LINF;
    for (auto &[x, y] : v) {
        ld t = ld(y) - b;
        c3 -= ld(x) * x * x;
        c2 += ld(x) * x * t;
        c1 -= x * t * t;
        c0 += t * t * t;
        l = min(l, t / x);
        r = max(r, t / x);
    }
    int t = 100;
    while (t--) {
        ld m = l + (r - l) / 2;
        if (f(m) > 0) l = m;
        else r = m;
    }
    cout << fixed << setprecision(15) << l << '\n';
    return 0;
}
