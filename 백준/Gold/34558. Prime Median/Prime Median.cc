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
constexpr int SZ = 1'000'002;

int n;
int p[SZ];

void init() {
    fill(p, p + SZ, 1);
    p[0] = p[1] = 0;
    for (int i = 4; i < SZ; i += 2) p[i] = 0;
    for (int i = 3; i < SZ; i += 2) {
        if (!p[i]) continue;
        for (int j = 2; i * j < SZ; ++j) {
            p[i * j] = 0;
        }
    }
    for (int i = 1; i < SZ; ++i) {
        p[i] += p[i - 1];
    }
}

int query(int a, int b) {
    int cnt = p[b] - p[a - 1];
    if (cnt % 2 == 0) return -1;
    int l = a - 1, r = b + 1;
    while (l + 1 < r) {
        int m = l + (r - l) / 2;
        if (p[m] - p[a - 1] <= cnt / 2) l = m;
        else r = m;
    }
    return r;
}

int main() {
    FASTIO;
    init();
    cin >> n;
    while (n--) {
        int a, b;
        cin >> a >> b;
        cout << query(a, b) << '\n';
    }
    return 0;
}
