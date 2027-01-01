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

using pil = pair<int, ll>;
using pli = pair<ll, int>;
constexpr int MAX_SZ = 500'001;

int deg[MAX_SZ], grp[MAX_SZ];
ll prefix[MAX_SZ], dist[2][MAX_SZ];
vector<pil> g[MAX_SZ];
vector<int> hub;

bool is_hub(int s) {
    return find(begin(hub), end(hub), s) != end(hub);
}

void bfs(int s, int id) {
    queue<int> q;
    q.emplace(s);
    grp[s] = id;
    prefix[s] = 0;
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (auto [nxt, c]: g[cur]) {
            if (!is_hub(nxt) && !grp[nxt]) {
                grp[nxt] = id;
                prefix[nxt] = prefix[cur] + c;
                q.emplace(nxt);
            }
        }
    }
}

void init(int v) {
    for (int i = 1; i <= v; ++i) {
        if (g[i].size() >= 3) hub.push_back(i);
    }

    for (int i = 1; i <= v; ++i) {
        if (hub.size() == 2) break;
        if (!is_hub(i)) hub.push_back(i);
    }

    for (int i = 1; i <= v; ++i) {
        if (is_hub(i)) continue;
        for (auto [j, c]: g[i]) {
            if (!is_hub(j)) ++deg[i];
        }
    }

    int id = 0;
    for (int i = 1; i <= v; ++i) {
        if (!is_hub(i) && !grp[i] && deg[i] <= 1) {
            bfs(i, ++id);
        }
    }
}

void dijkstra(int s, ll d[], int v) {
    fill(d + 1, d + v + 1, LINF);
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    bool vis[MAX_SZ] = {};

    d[s] = 0;
    pq.emplace(0, s);
    while (!pq.empty()) {
        auto [w, cur] = pq.top();
        pq.pop();

        if (vis[cur]) continue;
        vis[cur] = true;

        for (auto [nxt, c]: g[cur]) {
            if (!vis[nxt] && d[nxt] > d[cur] + c) {
                d[nxt] = d[cur] + c;
                pq.emplace(d[nxt], nxt);
            }
        }
    }
}

ll query(int a, int b) {
    ll ret = min(dist[0][a] + dist[0][b], dist[1][a] + dist[1][b]);
    if (grp[a] && grp[a] == grp[b]) ret = min(ret, abs(prefix[a] - prefix[b]));
    return ret;
}

int main() {
    FASTIO;
    int v, e, q;
    cin >> v >> e >> q;
    for (int i = 0; i < e; ++i) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        g[a].emplace_back(b, c);
        g[b].emplace_back(a, c);
    }

    init(v);
    dijkstra(hub[0], dist[0], v);
    dijkstra(hub[1], dist[1], v);
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << query(a, b) << '\n';
    }
    return 0;
}
