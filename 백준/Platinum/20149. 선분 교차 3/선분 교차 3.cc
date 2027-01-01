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

struct Point {
    ll x, y;

    bool operator<(const Point &p) const {
        return tie(x, y) < tie(p.x, p.y);
    }

    bool operator==(const Point &p) const {
        return x == p.x && y == p.y;
    }
};

ll cross(const Point &a, const Point &b, const Point &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool on_line(const Point &a, const Point &b, const Point &p) {
    return cross(a, b, p) == 0
           && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
           && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool intersect(const Point &a, const Point &b, const Point &c, const Point &d) {
    ll ab_c = cross(a, b, c);
    ll ab_d = cross(a, b, d);
    ll cd_a = cross(c, d, a);
    ll cd_b = cross(c, d, b);

    if (ab_c == 0 && on_line(a, b, c)) return true;
    if (ab_d == 0 && on_line(a, b, d)) return true;
    if (cd_a == 0 && on_line(c, d, a)) return true;
    if (cd_b == 0 && on_line(c, d, b)) return true;

    return ((ab_c < 0 && ab_d > 0) || (ab_c > 0 && ab_d < 0))
           && ((cd_a < 0 && cd_b > 0) || (cd_a > 0 && cd_b < 0));
}

int main() {
    FASTIO;
    ll x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    ll x3, y3, x4, y4;
    cin >> x3 >> y3 >> x4 >> y4;
    Point a{x1, y1}, b{x2, y2}, c{x3, y3}, d{x4, y4};
    if (intersect(a, b, c, d)) {
        cout << 1 << '\n';
        ll cd_a = cross(c, d, a), cd_b = cross(c, d, b);
        if (cd_a != cd_b) {
            double t = double(cd_a) / double(cd_a - cd_b);
            cout << fixed << setprecision(16)
                    << double(x1) + t * double(x2 - x1) << ' ' << double(y1) + t * double(y2 - y1) << '\n';
        } else {
            if (b < a) swap(a, b);
            if (d < c) swap(d, c);

            Point l = max(a, c);
            Point r = min(b, d);
            if (l == r) cout << l.x << ' ' << l.y << '\n';
        }
    } else {
        cout << 0 << '\n';
    }
    return 0;
}
