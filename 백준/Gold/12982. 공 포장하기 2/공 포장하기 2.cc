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
    int k; cin >> k;
    ll cur = 0;
    vector<int> cnt(k);
    for (int i = 0; i < k; ++i) {
        ll x;
        cin >> x;
        cur += (x + k - 1) / k;
        ++cnt[x % k];
    }
    ll ans = cur;
    for (int t = 1; t < k; ++t) {
        cur += 1 - cnt[t];
        ans = min(ans, cur);
    }
    cout << ans << '\n';
    return 0;
}