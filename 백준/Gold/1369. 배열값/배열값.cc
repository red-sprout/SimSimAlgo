#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n;
pii dp[1000][1000];
int mp[1000][1000];

int count_p(int a, int b) {
    int ret = 0;
    while (a) {
        if (a % b) break;
        a /= b;
        ++ret;
    }
    return ret;
}

pii dfs(int r, int c) {
    if (mp[r][c] == 0) return { INF, INF };
    if (r == n - 1 && c == n - 1) {
        return { count_p(mp[r][c], 2), count_p(mp[r][c], 5) };
    }
    pii &ret = dp[r][c], buf;
    if (ret.first != -1) return ret;
    ret = { INF, INF };
    if (r + 1 < n) {
        buf = dfs(r + 1, c);
        ret.first = min(ret.first, buf.first);
        ret.second = min(ret.second, buf.second);
    }
    if (c + 1 < n) {
        buf = dfs(r, c + 1);
        ret.first = min(ret.first, buf.first);
        ret.second = min(ret.second, buf.second);
    }
    if (ret.first != INF) ret.first += count_p(mp[r][c], 2);
    if (ret.second != INF) ret.second += count_p(mp[r][c], 5);
    return ret;
}

int main() {
    FASTIO;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> mp[i][j];
            dp[i][j] = { -1, -1 };
        }
    }
    pii res = dfs(0, 0);
    cout << min(res.first, res.second) << endl;
    return 0;
}