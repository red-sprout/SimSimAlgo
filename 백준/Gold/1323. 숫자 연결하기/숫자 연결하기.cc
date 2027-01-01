#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int main() {
    FASTIO;
    ll n, k;
    cin >> n >> k;
    ll r = 1, num = 0;
    int cnt = -1;
    for (ll x = n; x > 0; x /= 10) r = r * 10 % k;
    for (int i = 0; i < k; ++i) {
        num = (num * r + n) % k;
        if (num == 0) {
            cnt = i + 1;
            break;
        }
    }
    cout << cnt << endl;
    return 0;
}
