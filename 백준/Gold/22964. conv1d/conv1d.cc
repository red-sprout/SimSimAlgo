#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr ll MOD = 998'244'353;

ll mod_pow(ll a, ll b) {
    ll res = 1;
    for (; b; b >>= 1) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
    }
    return res;
}

int main() {
    FASTIO;
    ll n, k, x; cin >> n >> k >> x;
    ll s = k * mod_pow(x, n + k - 2) % MOD * mod_pow(x * (x + 1) / 2 % MOD, 2) % MOD;
    for (ll i = 0; i < n - k + 1; ++i) {
        cout << s << " ";
    }
    cout << '\n';
    return 0;
}