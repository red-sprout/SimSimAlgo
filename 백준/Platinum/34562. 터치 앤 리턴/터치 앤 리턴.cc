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

int n, m, k;
ll w[20][20], dp[1 << 20][20], dist[20];
int score[100'001];

void solve() {
    dp[1][0] = 0;
    for (int bit = 1; bit < (1 << n); bit += 2) {
        int cnt = bitset<20>(bit).count() - 1;
        for (int u = 0; u < n; ++u) {
            if (dp[bit][u] == LINF) continue;
            dist[cnt] = min(dist[cnt], dp[bit][u] + w[u][0]);
            for (int v = 1; v < n; ++v) {
                if (bit & (1 << v)) continue;
                int nxt = bit | (1 << v);
                dp[nxt][v] = min(dp[nxt][v], dp[bit][u] + w[u][v]);
            }
        }
    }
}

int main() {
    FASTIO;
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i) {
        fill(w[i], w[i] + n, LINF);
        w[i][i] = 0;
    }
    for (int i = 0; i < (1 << n); ++i) fill(dp[i], dp[i] + n, LINF);
    while (m--) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        --a, --b;
        w[a][b] = min(w[a][b], c);
        w[b][a] = min(w[b][a], c);
    }

    for (int k = 1; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                w[i][j] = min(w[i][j], w[i][k] + w[k][j]);
            }
        }
    }

    fill(dist, dist + n, LINF);
    solve();
    for (int i = 1; i < n; ++i) {
        if (dist[i] > k) continue;
        for (int j = dist[i]; j <= k; ++j) {
            score[j] = max(score[j], score[j - dist[i]] + i * i);
        }
    }
    cout << score[k] << endl;
    return 0;
}
