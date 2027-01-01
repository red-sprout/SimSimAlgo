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

constexpr int SZ = 2020;

int c[SZ], p[SZ][SZ];
ll w[SZ][SZ], b[SZ], a[SZ];
ll weight[SZ], bias;

void init(int m) {
    bias = b[m + 1];
    for (int i = 1; i <= m; ++i) {
        ll v = w[m + 1][i];
        for (int j = 1; j <= c[i]; ++j) {
            weight[p[i][j]] += v * w[i][j];
        }
        bias += v * b[i];
    }
}

ll solution(int n) {
    ll z = bias;
    for (int i = 1; i <= n; ++i) {
        z += weight[i] * a[i];
    }
    return z;
}

int main() {
    FASTIO;
    int n, m, q; cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i) {
        cin >> c[i];
        for (int j = 1; j <= c[i]; ++j) cin >> p[i][j];
        for (int j = 1; j <= c[i]; ++j) cin >> w[i][j];
        cin >> b[i];
    }
    for (int i = 1; i <= m; ++i) cin >> w[m + 1][i];
    cin >> b[m + 1];
    init(m);
    while (q--) {
        for (int i = 1; i <= n; ++i) cin >> a[i];
        cout << solution(n) << '\n';
    }
    return 0;
}