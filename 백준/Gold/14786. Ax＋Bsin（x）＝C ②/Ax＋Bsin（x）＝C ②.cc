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
constexpr ld pi = 3.14159265358979323846264338327950288419716939937510L;

ld a, b, c;

ld normalize(ld x) {
    return x - ll(x / (2 * pi)) * 2 * pi;
}

ld sin_(ld x) {
    x = normalize(x);
    if (x > pi) x -= 2 * pi;
    if (x < -pi) x += 2 * pi;
    ld ret = x, t = x;
    for (int i = 1; i < 100; ++i) {
        t *= -x * x / (2 * i * (2 * i + 1));
        ret += t;
    }
    return ret;
}

int main() {
    FASTIO;
    cin >> a >> b >> c;
    int t = 100;
    ld l = (c - b) / a, r = (c + b) / a;
    while (t--) {
        ld m = l + (r - l) / 2;
        if (a * m + b * sin_(m) - c > 0) r = m;
        else l = m;
    }
    cout << fixed << setprecision(30) << l << '\n';
    return 0;
}
