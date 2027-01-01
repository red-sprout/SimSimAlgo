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

    Point(ll x, ll y) : x(x), y(y) {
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

bool on_line(const Point &a, const Point &b, const Point &p) {
    return cross(a, b, p) == 0
           && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
           && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool contains(const vector<Point> &hull, const Point &p) {
    int sz = hull.size();
    bool ret = false;
    for (int i = 0; i < sz; ++i) {
        const Point &a = hull[i], &b = hull[(i + 1) % sz];
        if (on_line(a, b, p)) return true;
        if ((a.y > p.y) == (b.y > p.y)) continue;
        if ((cross(a, b, p) > 0) == (b.y > a.y)) ret = !ret;
    }
    return ret;
}

int main() {
    FASTIO;
    int n;
    cin >> n;
    vector<Point> hull;
    hull.reserve(n);
    for (int i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        hull.emplace_back(x, y);
    }
    for (int i = 0; i < 3; ++i) {
        int x, y;
        cin >> x >> y;
        Point p(x, y);
        cout << contains(hull, p) << '\n';
    }
    return 0;
}
