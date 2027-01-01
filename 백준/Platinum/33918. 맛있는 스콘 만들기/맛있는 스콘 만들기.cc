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

int dp[200][25'001];
int b[200];

int solution(int n, int m, int c, int d) {
    for (int j = 1; j <= m; ++j) dp[0][j] = m - abs(b[0] - j);

    for (int t = 1; t < n; ++t) {
        for (int i = 1; i <= c; ++i) {
            deque<int> dq;
            int r = i;
            for (int j = i; j <= m; j += c) {
                while (r <= m && r <= j + d) {
                    while (!dq.empty() && dp[t - 1][dq.back()] <= dp[t - 1][r]) dq.pop_back();
                    dq.push_back(r);
                    r += c;
                }
                while (!dq.empty() && dq.front() < j - d) dq.pop_front();
                dp[t][j] = m - abs(b[t] - j) + dp[t - 1][dq.front()];
            }
        }
    }

    int ret = 0;
    for (auto ele : dp[n - 1]) ret  = max(ret, ele);
    return ret;
}

int main() {
    FASTIO;
    int n, m, c, d;
    cin >> n >> m >> c >> d;
    for (int i = 0; i < n; ++i) cin >> b[i];
    cout << solution(n, m, c, d) << '\n';
    return 0;
}
