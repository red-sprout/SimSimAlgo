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

int n;
ll x[1'000'000], y[1'000'000];
ll sx, sy, sxx, sxy;

void init() {
    sx = 0; sy = 0; sxx = 0; sxy = 0;
    for (int i = 0; i < n; ++i) {
        sx += x[i];
        sy += y[i];
        sxx += x[i] * x[i];
        sxy += x[i] * y[i];
    }
}

int main() {
    FASTIO;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
    }
    init();
    if (n * sxx == sx * sx) {
        cout << "EZPZ" << '\n';
    } else {
        double a = double(n * sxy - sx * sy) / double(n * sxx - sx * sx);
        double b = (double(sy) - a * double(sx)) / double(n);
        cout << fixed << setprecision(15) << a << ' ' << b << '\n';
    }
    return 0;
}