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
    int mp[30][30];
    memset(mp, 0, sizeof(mp));
    for (int i = 0; i < 14; ++i) {
        mp[14][i] = 1;
        mp[i][15] = 15;
        mp[15][i + 16] = 15 * 15;
        mp[i + 16][14] = 15 * 15 * 15;
    }
    for (int i = 0; i < 30; ++i) {
        for (int j = 0; j < 30; ++j) {
            cout << mp[i][j] << " ";
        }
        cout << '\n';
    }
    return 0;
}