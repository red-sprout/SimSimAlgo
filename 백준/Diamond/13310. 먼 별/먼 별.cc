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

int n, tt;
vector<array<ll, 4> > stars;
vector<pll> p;

ll cross(const pll &a, const pll &b, const pll &c) {
    return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
}

ll dist2(const pll &a, const pll &b) {
    ll dx = a.first - b.first;
    ll dy = a.second - b.second;
    return dx * dx + dy * dy;
}

vector<pll> convex_hull() {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 1) return p;

    vector<pll> h;
    for (const pll &a: p) {
        while (h.size() >= 2 && cross(h[h.size() - 2], h.back(), a) <= 0) h.pop_back();
        h.push_back(a);
    }

    int k = h.size();
    for (int i = p.size() - 2; i >= 0; --i) {
        while (h.size() > k && cross(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
        h.push_back(p[i]);
    }

    h.pop_back();
    return h;
}

ll rotating_calipers(const vector<pll> &hull) {
    int n = hull.size();
    if (n == 1) return 0;
    if (n == 2) return dist2(hull[0], hull[1]);

    int j = 1;
    ll mx = 0;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        while (cross(hull[i], hull[ni], hull[j])
               < cross(hull[i], hull[ni], hull[(j + 1) % n])) {
            j = (j + 1) % n;
        }

        mx = max(mx, dist2(hull[i], hull[j]));
        mx = max(mx, dist2(hull[ni], hull[j]));
        int nj = (j + 1) % n;
        if (cross(hull[i], hull[ni], hull[j]) == cross(hull[i], hull[ni], hull[nj])) {
            mx = max(mx, dist2(hull[i], hull[nj]));
            mx = max(mx, dist2(hull[ni], hull[nj]));
        }
    }
    return mx;
}

ll f(ll t) {
    p.clear();
    for (auto [x, y, dx, dy]: stars) {
        p.emplace_back(x + t * dx, y + t * dy);
    }
    return rotating_calipers(convex_hull());
}

int main() {
    FASTIO;
    cin >> n >> tt;
    stars.reserve(n);
    p.reserve(n);
    for (int i = 0; i < n; ++i) {
        ll x, y, dx, dy;
        cin >> x >> y >> dx >> dy;
        stars.push_back({x, y, dx, dy});
    }

    ll l = 0, r = tt;
    while (r - l > 2) {
        ll m1 = l + (r - l) / 3;
        ll m2 = r - (r - l) / 3;
        if (f(m1) > f(m2)) l = m1;
        else r = m2;
    }

    ll d = LINF;
    ll t = l;
    for (ll i = l; i <= r; ++i) {
        ll cur = f(i);
        if (cur < d) {
            d = cur;
            t = i;
        }
    }
    cout << t << '\n' << d;
    return 0;
}
