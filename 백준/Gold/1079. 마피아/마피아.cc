#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pil = pair<int, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n, m, g[16], r[16][16];
bool vis[16];

int dfs(int cur) {
    if (cur == n - 1) return 0;
    int night = 0;
    if ((n - cur) % 2) {
        int idx = 0, val = -INF;
        for (int i = 0; i < n; ++i) {
            if (vis[i]) continue;
            if (val < g[i]) {
                idx = i;
                val = g[i];
            }
        }
        if (idx == m) return 0;
        vis[idx] = true;
        night = dfs(cur + 1);
        vis[idx] = false;
    } else {
        for (int i = 0; i < n; ++i) {
            if (i == m || vis[i]) continue;
            vis[i] = true;
            for (int j = 0; j < n; ++j) g[j] += r[i][j];
            night = max(night, dfs(cur + 1) + 1);
            for (int j = 0; j < n; ++j) g[j] -= r[i][j];
            vis[i] = false;
        }
    }
    return night;
}

int main() {
    FASTIO;
    cin >> n;
    for (int i = 0; i < n; ++i) cin >> g[i];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> r[i][j];
        }
    }
    cin >> m;
    cout << dfs(0) << endl;
    return 0;
}
