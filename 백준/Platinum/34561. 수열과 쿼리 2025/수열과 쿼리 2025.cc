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
constexpr int SZ = 300'001;

int n, m, par[SZ], a[SZ], val[SZ];

int get_par(int x) {
    if (par[x] == x) return x;
    return par[x] = get_par(par[x]);
}

void union_par(int x, int y) {
    x = get_par(x);
    y = get_par(y);
    par[x] = y;
}

void update_val(int x, int y) {
    if (x == y || !val[x]) return;
    if (val[y]) union_par(val[x], val[y]);
    else val[y] = val[x];
    a[get_par(val[y])] = y;
    val[x] = 0;
}

int main() {
    FASTIO;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        par[i] = i;
        if (val[a[i]]) par[i] = val[a[i]];
        else val[a[i]] = i;
    }
    cin >> m;
    while (m--) {
        int cmd, x, y;
        cin >> cmd;
        switch (cmd) {
            case 1:
                cin >> x >> y;
                update_val(x, y);
                break;
            case 2:
                cin >> x;
                cout << a[get_par(x)] << '\n';
                break;
        }
    }
    return 0;
}
