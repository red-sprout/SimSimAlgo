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

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

set<int> g[10001];
int group[10001];
int cnt[10001];

int get_node(int n, int r, int c) {
    return n * r + c;
}

void add_edge(int n, int r1, int c1, int r2, int c2) {
    int node1 = get_node(n, r1, c1);
    int node2 = get_node(n, r2, c2);
    g[node1].emplace(node2);
    g[node2].emplace(node1);
}

void bfs(int n, int r, int c, int idx) {
    queue<pii> q;
    q.emplace(r, c);
    group[get_node(n, r, c)] = idx;
    while (!q.empty()) {
        auto [cr, cc] = q.front(); q.pop();
        int node = get_node(n, cr, cc);
        for (int i = 0; i < 4; ++i) {
            int nr = cr + dr[i];
            int nc = cc + dc[i];
            if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;

            int nxt = get_node(n, nr, nc);
            if (group[nxt] || g[node].find(nxt) != g[node].end()) continue;

            group[nxt] = idx;
            q.emplace(nr, nc);
        }
    }
}

int main() {
    FASTIO;
    int n, k, road;
    cin >> n >> k >> road;
    for (int i = 0; i < road; ++i) {
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;
        add_edge(n, r1 - 1, c1 - 1, r2 - 1, c2 - 1);
    }

    int idx = 0;
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (!group[get_node(n, r, c)])
                bfs(n, r, c, ++idx);
        }
    }

    for (int i = 0; i < k; ++i) {
        int r, c;
        cin >> r >> c;
        ++cnt[group[get_node(n, r - 1, c - 1)]];
    }

    int sum = k * (k - 1) / 2;
    for (int i = 1; i <= idx; ++i) {
        sum -= cnt[i] * (cnt[i] - 1) / 2;
    }
    cout << sum << '\n';
    return 0;
}