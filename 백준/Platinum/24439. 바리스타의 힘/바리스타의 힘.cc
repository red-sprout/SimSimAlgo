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

const int dr[] = {0, 1, 0, -1};
const int dc[] = {1, 0, -1, 0};

bool mp[1000][1000];
int dist[1000][1000][6];

int bfs(int n, int m) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            for (int k = 0; k < 6; ++k) {
                dist[i][j][k] = INF;
            }
        }
    }
    queue<array<int, 3> > q;
    dist[0][0][0] = 0;
    q.push({0, 0, 0});

    while (!q.empty()) {
        auto [r, c, s] = q.front();
        q.pop();
        if (r == n - 1 && c == m - 1) return dist[r][c][s];
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            int ns = s;

            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (s == 0) {
                if (mp[nr][nc]) ns = d + 1;
            } else if (s == 5) {
                if (mp[nr][nc]) continue;
            } else if (s != d + 1) {
                if (mp[nr][nc]) continue;
                ns = 5;
            }

            if (dist[nr][nc][ns] != INF) continue;
            dist[nr][nc][ns] = dist[r][c][s] + 1;
            q.push({nr, nc, ns});
        }
    }
    return -1;
}

int main() {
    FASTIO;
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < m; ++j) {
            mp[i][j] = row[j] == '1';
        }
    }
    cout << bfs(n, m) << '\n';
    return 0;
}
