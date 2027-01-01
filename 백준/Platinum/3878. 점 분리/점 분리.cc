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

    bool operator<(const Point& p) const {
        return tie(x, y) < tie(p.x, p.y);
    }

    bool operator==(const Point& p) const {
        return x == p.x && y == p.y;
    }
};

ll cross(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

ll dist2(const Point& a, const Point& b) {
    ll dx = a.x - b.x;
    ll dy = a.y - b.y;
    return dx * dx + dy * dy;
}

vector<Point> convex_hull(vector<Point> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 1) return p;

    vector<Point> lo, up;
    auto append = [](vector<Point>& h, const Point& q) {
        while (h.size() >= 2 && cross(h[h.size() - 2], h.back(), q) <= 0) h.pop_back();
        h.push_back(q);
    };

    for (const Point& q : p) append(lo, q);
    for (auto it = p.rbegin(); it != p.rend(); ++it) append(up, *it);

    lo.pop_back();
    up.pop_back();
    lo.insert(lo.end(), up.begin(), up.end());
    return lo;
}

bool on_line(const Point& a, const Point& b, const Point& p) {
    return cross(a, b, p) == 0
        && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
        && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool intersect(const Point& a, const Point& b, const Point& c, const Point& d) {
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

bool contains(const vector<Point> & hull, const Point& p) {
    int sz = hull.size();
    if (sz == 1) return hull[0] == p;
    if (sz == 2) return on_line(hull[0], hull[1], p);

    for (int i = 0; i < sz; ++i) {
        if (cross(hull[i], hull[(i + 1) % sz], p) < 0) return false;
    }
    return true;
}

bool solution(const vector<Point>& black, const vector<Point>& white) {
    vector<Point> hull_a = convex_hull(black), hull_b = convex_hull(white);
    int n = hull_a.size(), m = hull_b.size();

    if (contains(hull_a, hull_b[0])) return false;
    if (contains(hull_b, hull_a[0])) return false;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (intersect(hull_a[i], hull_a[(i + 1) % n],hull_b[j], hull_b[(j + 1) % m])) return false;
        }
    }
    return true;
}

int main() {
    FASTIO;
    int t, n, m; cin >> t;
    vector<Point> black, white;
    while (t--) {
        cin >> n >> m;
        int x, y;
        for (int i = 0; i < n; ++i) {
            cin >> x >> y;
            black.push_back({x, y});
        }
        for (int i = 0; i < m; ++i) {
            cin >> x >> y;
            white.push_back({x, y});
        }

        cout << (solution(black, white) ? "YES" : "NO")<< '\n';
        black.clear(); white.clear();
    }
    return 0;
}