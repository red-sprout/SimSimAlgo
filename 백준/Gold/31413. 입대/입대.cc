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

int main() {
    FASTIO;
    int n, m, s[1000], dp[1001][1001], a, d;
    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }
    cin >> a >> d;
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (dp[i][j] == -1) continue;
            dp[i + 1][j] = max(dp[i + 1][j], dp[i][j] + s[i]);
            int nxt = min(n, i + d);
            dp[nxt][j + 1] = max(dp[nxt][j + 1], dp[i][j] + a);
        }
    }
    int cnt = -1;
    for (int j = 0; j <= n; ++j) {
        if (dp[n][j] >= m) {
            cnt = j;
            break;
        }
    }
    cout << cnt << '\n';
    return 0;
}