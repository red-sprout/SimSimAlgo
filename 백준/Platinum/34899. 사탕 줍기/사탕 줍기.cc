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
    bool mp[200][200];
    memset(mp, 0, sizeof(mp));
    fill(mp[0], mp[0] + 200, true);
    for (int r = 2, c = 0; r + 1 < 200 && c + 3 < 200; ++r, c += 3) {
        for (int dr = 0; dr < 2; ++dr) {
            for (int dc = 0; dc < 4; ++dc) {
                if (dr == 0 && dc >= 2) continue;
                mp[r + dr][c + dc] = true;
            }
        }
    }

    mp[1][0] = mp[2][0] = true;
    ll x; cin >> x;
    int k = 0;
    for (ll t = x; t > 0; t >>= 1) {
        ++k;
    }

    for (int i = 0; i < k - 1; ++i) {
        if (x & (1ll << (k - i - 2))) {
            for (int r = 1; r <= i + 2; ++r) {
                if (mp[r][3 * i + 3]) break;
                mp[r][3 * i + 3] = true;
            }
        }
    }

    cout << k + 2 << ' ' << 3 * k - 2 << '\n';
    for (int i = 0; i < k + 2; ++i) {
        for (int j = 0; j < 3 * k - 2; ++j) {
            cout << mp[i][j] << ' ';
        }
        cout << '\n';
    }
    return 0;
}