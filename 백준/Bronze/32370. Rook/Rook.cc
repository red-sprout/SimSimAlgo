#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pil = pair<int, ll>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int a, b, x, y;

int main() {
    FASTIO;
    cin >> a >> b >> x >> y;
    if (a > 0 && b > 0) {
        cout << 2 << '\n';
    } else if (a == 0 && x == 0 && b > y) {
        cout << 3 << '\n';
    } else if (b == 0 && y == 0 && a > x) {
        cout << 3 << '\n';
    } else {
        cout << 1 << '\n';
    }
    return 0;
}
