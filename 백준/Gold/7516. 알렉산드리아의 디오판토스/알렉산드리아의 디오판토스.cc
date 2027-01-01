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

vector<pii> factorize(int n) {
    vector<pii> ret;
    for (int p = 2; p * p <= n; p += (p == 2 ? 1 : 2)) {
        int cnt = 0;
        while (n % p == 0) {
            n /= p;
            ++cnt;
        }
        if (cnt > 0) {
            ret.emplace_back(p, cnt);
        }
    }
    if (n != 1) ret.emplace_back(n, 1);
    return ret;
}

int query(int n) {
    int ret = 1;
    vector<pii> n_factors = factorize(n);
    for (auto [p, cnt]: n_factors) {
        ret *= 2 * cnt + 1;
    }
    return (ret + 1) / 2;
}

int main() {
    FASTIO;
    int t;
    cin >> t;
    for (int i = 1; i <= t; ++i) {
        int n;
        cin >> n;
        cout << "Scenario #" << i << ":" << '\n';
        cout << query(n) << '\n';
        if (i < t) cout << '\n';
    }
    return 0;
}
