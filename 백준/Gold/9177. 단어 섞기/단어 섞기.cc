#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using i128 = __int128_t;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

string s1, s2, t;
int l1, l2;
int dp[201][201];

bool dfs(int i1, int i2) {
    int cur = i1 + i2;
    if (cur == l1 + l2) return true;

    int &ret = dp[i1][i2];
    if (ret != -1) return ret;

    ret = 0;
    if (i1 < l1 && s1[i1] == t[cur]) ret = ret || dfs(i1 + 1, i2);
    if (i2 < l2 && s2[i2] == t[cur]) ret = ret || dfs(i1, i2 + 1);
    return ret;
}

bool solve() {
    l1 = s1.length();
    l2 = s2.length();
    memset(dp, -1, sizeof(dp));
    return dfs(0, 0);
}

int main() {
    FASTIO;
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> s1 >> s2 >> t;
        cout << "Data set " << i << ": " << (solve() ? "yes" : "no") << '\n';
    }
    return 0;
}
