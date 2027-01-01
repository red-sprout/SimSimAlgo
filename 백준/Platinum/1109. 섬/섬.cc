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

const int dr[] = {-1, 0, 1, 0, 1, 1, -1, -1};
const int dc[] = {0, -1, 0, 1, -1, 1, -1, 1};

int n, m, island[50][50];
bool mp[50][50], vis[50][50];
vector<int> dep, par, h;

void bfs1(int rr, int cc, int idx) {
    queue<pii> q;
    q.emplace(rr, cc);
    island[rr][cc] = idx;
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int i = 0; i < 8; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (0 <= nr && nr < n && 0 <= nc && nc < m && mp[nr][nc] && island[nr][nc] == -1) {
                q.emplace(nr, nc);
                island[nr][nc] = idx;
            }
        }
    }
}

void bfs2(int rr, int cc, int p, int hh) {
    if (vis[rr][cc]) return;
    if (island[rr][cc] != -1) {
        vis[rr][cc] = true;
        int id = island[rr][cc];
        if (dep[id] == -1) {
            dep[id] = hh;
            par[id] = p;
        }
        return;
    }
    queue<pii> q;
    q.emplace(rr, cc);
    vis[rr][cc] = true;
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (0 <= nr && nr < n && 0 <= nc && nc < m && !vis[nr][nc]) {
                int id = island[nr][nc];
                if (id != -1) {
                    vis[nr][nc] = true;
                    if (dep[id] == -1) {
                        dep[id] = hh;
                        par[id] = p;
                    }
                    continue;
                }
                q.emplace(nr, nc);
                vis[nr][nc] = true;
            }
        }
    }
}

int main() {
    FASTIO;
    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < m; ++j) {
            mp[i][j] = row[j] == 'x';
            island[i][j] = -1;
        }
    }
    int idx = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (mp[i][j] && island[i][j] == -1) bfs1(i, j, idx++);
        }
    }
    dep.resize(idx, -1);
    par.resize(idx, -1);
    h.resize(idx, 0);
    for (int i = 0; i < n; ++i) {
        bfs2(i, 0, -1, 0);
        bfs2(i, m - 1, -1, 0);
    }
    for (int j = 0; j < m; ++j) {
        bfs2(0, j, -1, 0);
        bfs2(n - 1, j, -1, 0);
    }
    int val = 0;
    while (true) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (island[i][j] != -1 && dep[island[i][j]] != -1) vis[i][j] = true;
            }
        }
        bool flag = true;
        for (auto ele : dep) {
            if (ele == -1) {
                flag = false;
                break;
            }
        }
        if (flag) break;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (island[i][j] != -1 && dep[island[i][j]] == val) {
                    for (int d = 0; d < 4; ++d) {
                        int nr = i + dr[d];
                        int nc = j + dc[d];
                        if (0 <= nr && nr < n && 0 <= nc && nc < m && !vis[nr][nc]) {
                            bfs2(nr, nc, island[i][j], val + 1);
                        }
                    }
                }
            }
        }
        ++val;
    }
    int mx = 0;
    for (int d = val; d > 0; --d) {
        for (int i = 0; i < idx; ++i) {
            if (dep[i] != d) continue;
            int p = par[i];
            h[p] = max(h[p], h[i] + 1);
            mx = max(mx, h[p]);
        }
    }
    if (idx == 0) {
        cout << -1 << endl;
        return 0;
    }
    vector<int> cnt(mx + 1, 0);
    for (auto ele : h) ++cnt[ele];
    for (auto ele : cnt) cout << ele << ' ';
    cout << endl;
    return 0;
}