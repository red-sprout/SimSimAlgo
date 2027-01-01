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

int p[4];
int dp[2001][2001];
vector<bool> a, b;

int dfs(int n, int aidx, int bidx) {
    aidx = min(aidx, n);
    bidx = min(bidx, n);
    if (aidx == n && bidx == n) return 0;
    if (dp[aidx][bidx] != INF) return dp[aidx][bidx];

    int res = INF;
    if (aidx <= bidx) {
        if (!a[aidx]) return dp[aidx][bidx] = dfs(n, aidx + 1, bidx);
        res = min(res, dfs(n, aidx + 1, bidx) + p[0]);
        res = min(res, dfs(n, aidx + 3, bidx) + p[1]);
        res = min(res, dfs(n, aidx + 5, bidx) + p[2]);
    } else {
        if (!b[bidx]) return dp[aidx][bidx] = dfs(n, aidx, bidx + 1);
        res = min(res, dfs(n, aidx, bidx + 1) + p[0]);
        res = min(res, dfs(n, aidx, bidx + 3) + p[1]);
        res = min(res, dfs(n, aidx, bidx + 5) + p[2]);
    }

    int idx = min(aidx, bidx) + 4;
    res = min(res, dfs(n, max(aidx, idx), max(bidx, idx)) + p[3]);
    return dp[aidx][bidx] = res;
}

int solution(int n) {
    memset(dp, INF, sizeof(dp));
    return dfs(n, 0, 0);
}

int main() {
    FASTIO;
    int n; string astr, bstr;
    cin >> n >> astr >> bstr;
    cin >> p[0] >> p[1] >> p[2] >> p[3];
    for (int i = 0; i < n; ++i) {
        a.emplace_back(astr[i] == '1');
        b.emplace_back(bstr[i] == '1');
    }
    cout << solution(n) << '\n';
    return 0;
}