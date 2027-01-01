#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n, dp[59][1 << 18 | 1];

int main() {
    FASTIO;
    cin >> n;
    int res = 0;
    memset(dp, -1, sizeof dp);
    for (int i = 0; i < n; ++i) {
        int v;
        cin >> v;
        dp[v][i] = i + 1;
        res = max(res, v);
    }
    for (int i = 1; i < 58; ++i) {
        for (int j = 0; j < n; ++j) {
            int idx = dp[i][j];
            if (idx != -1 && idx < n && dp[i][idx] != -1) {
                dp[i + 1][j] = dp[i][idx];
                res = max(res, i + 1);
            }
        }
    }
    cout << res << endl;
    return 0;
}
