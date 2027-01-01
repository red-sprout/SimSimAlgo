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

int deg[200'001];
int root[200'001];
vector<int> g[200'001];

void init_cycle(int n) {
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        deg[i] = g[i].size();
        if (deg[i] == 1) q.emplace(i);
    }

    while (!q.empty()) {
        auto cur = q.front(); q.pop();
        deg[cur] = 0;
        for (auto nxt : g[cur]) {
            if (!deg[nxt]) continue;
            if (--deg[nxt] == 1) q.emplace(nxt);
        }
    }
}

void bfs(int s) {
    queue<int> q;
    root[s] = s; q.emplace(s);
    while (!q.empty()) {
        auto cur = q.front(); q.pop();
        for (auto nxt : g[cur]) {
            if (deg[nxt] == 2 || root[nxt]) continue;
            root[nxt] = s; q.emplace(nxt);
        }
    }
}

void init_tree(int n) {
    for (int i = 1; i <= n; ++i) {
        if (deg[i] == 2) bfs(i);
    }
}

int main() {
    FASTIO;
    int n, q; cin >> n >> q;
    for (int i = 0; i < n; ++i) {
        int u, v; cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    init_cycle(n);
    init_tree(n);
    while (q--) {
        int u, v; cin >> u >> v;
        cout << (root[u] == root[v] ? 1 : 2) << '\n';
    }
    return 0;
}