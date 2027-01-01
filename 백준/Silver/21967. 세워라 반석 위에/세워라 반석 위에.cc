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

int n, cnt[11];

int diff() {
    int l = 0, r = 0;
    for (int i = 1; i <= 10; ++i) {
        if (!cnt[i]) continue;
        if (!l) l = i;
        r = i;
    }
    return r - l;
}

int main() {
    FASTIO;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    int l = 0, r = 0, res = 0;
    while (r < n) {
        ++cnt[a[r]];
        while (diff() > 2) --cnt[a[l++]];
        res = max(res, r - l + 1);
        ++r;
    }
    cout << res << endl;
    return 0;
}
