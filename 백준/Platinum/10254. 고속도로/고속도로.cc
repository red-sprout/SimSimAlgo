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

    Point(ll _x, ll _y) : x(_x), y(_y) {
    }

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

ll dist2(const Point &a, const Point &b) {
    ll dx = a.x - b.x;
    ll dy = a.y - b.y;
    return dx * dx + dy * dy;
}

vector<Point> convex_hull(vector<Point> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 1) return p;

    vector<Point> lo, up;
    auto append = [](vector<Point> &h, const Point &q) {
        while (h.size() >= 2 && cross(h[h.size() - 2], h.back(), q) <= 0) h.pop_back();
        h.push_back(q);
    };

    for (const Point &q: p) append(lo, q);
    for (auto it = p.rbegin(); it != p.rend(); ++it) append(up, *it);

    lo.pop_back();
    up.pop_back();
    lo.insert(lo.end(), up.begin(), up.end());
    return lo;
}

pair<Point, Point> rotating_calipers(const vector<Point> &p) {
    vector<Point> hull = convex_hull(p);
    int n = hull.size();
    if (n == 1) return {hull[0], hull[0]};
    if (n == 2) return {hull[0], hull[1]};

    int j = 1;
    ll mx = 0;
    pair<Point, Point> ret = {hull[0], hull[1]};

    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        while (cross(hull[i], hull[ni], hull[j])
               < cross(hull[i], hull[ni], hull[(j + 1) % n])) {
            j = (j + 1) % n;
        }

        ll d;
        d = dist2(hull[i], hull[j]);
        if (d > mx) {
            mx = d;
            ret = {hull[i], hull[j]};
        }
        d = dist2(hull[ni], hull[j]);
        if (d > mx) {
            mx = d;
            ret = {hull[ni], hull[j]};
        }
        int nj = (j + 1) % n;
        if (cross(hull[i], hull[ni], hull[j]) == cross(hull[i], hull[ni], hull[nj])) {
            d = dist2(hull[i], hull[nj]);
            if (d > mx) {
                mx = d;
                ret = {hull[i], hull[nj]};
            }
            d = dist2(hull[ni], hull[nj]);
            if (d > mx) {
                mx = d;
                ret = {hull[ni], hull[nj]};
            }
        }
    }
    return ret;
}

int main() {
    FASTIO;
    int t, n;
    cin >> t;
    while (t--) {
        cin >> n;
        vector<Point> p;
        p.reserve(n);
        for (int i = 0; i < n; ++i) {
            ll x, y;
            cin >> x >> y;
            p.emplace_back(x, y);
        }
        pair<Point, Point> pp = rotating_calipers(p);
        cout << pp.first.x << " " << pp.first.y << " " << pp.second.x << " " << pp.second.y << '\n';
    }
    return 0;
}
