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
constexpr int MAXN = 4'000'001;

ll fact[MAXN] = { 1LL }, inv_fact[MAXN] = { 1LL };

ll mod_pow(ll a, ll b) {
    ll res = 1LL;
    for (; b; b >>= 1, a = a * a % MOD) if (b & 1) res = res * a % MOD;
    return res;
}

int main() {
    FASTIO;
    int m; cin >> m;
    for (int i = 1; i < MAXN; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[MAXN - 1] = mod_pow(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 1; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * i % MOD;
    while (m--) {
        int n, k; cin >> n >> k;
        cout << fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD << '\n';
    }
    return 0;
}