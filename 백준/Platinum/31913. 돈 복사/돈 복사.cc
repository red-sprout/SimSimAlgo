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

int n, m;
vector<tuple<int, int, int> > edges;
vector<ll> dist;

bool bellman_ford(int cost) {
    dist.assign(n + 1, -LINF);
    dist[0] = cost;
    for (int i = 0; i <= n; ++i) {
        bool flag = false;
        for (auto &[u, v, w]: edges) {
            if (dist[u] == -LINF) continue;
            ll nxt = dist[u] - w;
            if (nxt < 0 || nxt <= dist[v]) continue;
            if (i == n) return false;
            dist[v] = nxt;
            flag = true;
        }
        if (!flag) break;
    }
    return true;
}

int main() {
    FASTIO;
    cin >> n >> m;
    while (m--) {
        int cmd, i1, i2, c;
        cin >> cmd;
        switch (cmd) {
            case 1:
                cin >> c >> i1;
                edges.emplace_back(0, i1, c);
                break;
            case 2:
                cin >> i1 >> c;
                edges.emplace_back(i1, 0, -c);
                break;
            case 3:
                cin >> i1 >> i2;
                edges.emplace_back(i1, i2, 0);
                break;
            case 4:
                cin >> i1 >> c >> i2;
                edges.emplace_back(i1, i2, c);
                break;
            case 5:
                cin >> i1 >> i2 >> c;
                edges.emplace_back(i1, i2, -c);
                break;
        }
    }
    int l = -1, r = (2 * n + 1) * 1000;
    if (bellman_ford(r)) {
        cout << "INF" << endl;
    } else {
        while (l + 1 < r) {
            int mid = l + (r - l) / 2;
            if (bellman_ford(mid)) l = mid;
            else r = mid;
        }
        cout << r << endl;
    }
    return 0;
}
