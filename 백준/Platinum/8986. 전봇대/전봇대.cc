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

int n;
ll x[100'000];

ll f(ll d) {
    ll y = 0;
    for (int i = 0; i < n; ++i) y += abs(x[i] - i * d);
    return y;
}

ll ternary_search(ll l, ll r) {
    while (r - l > 2) {
        ll m1 = l + (r - l) / 3;
        ll m2 = r - (r - l) / 3;
        if (f(m1) > f(m2)) l = m1;
        else r = m2;
    }

    ll ans = LINF;
    for (ll d = l; d <= r; ++d) ans = min(ans, f(d));
    return ans;
}

int main() {
    FASTIO;
    cin >> n;
    for (int i = 0; i < n; ++i) cin >> x[i];
    cout << ternary_search(0, x[n - 1]) << '\n';
    return 0;
}