#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pil = pair<int, ll>;
using tiii = tuple<int, int, int>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

int n;
bool mp[50][50], vis[50][50][251];

bool bfs(int cost) {
    queue<tiii> q;
    memset(vis, false, sizeof vis);
    q.emplace(0, 0, 0);
    vis[0][0][0] = true;
    while (!q.empty()) {
        auto [r, c, cnt] = q.front();
        q.pop();
        if (r == n - 1 && c == n - 1) return true;
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (0 <= nr && nr < n && 0 <= nc && nc < n) {
                if (mp[nr][nc]) {
                    if (vis[nr][nc][cnt]) continue;
                    vis[nr][nc][cnt] = true;
                    q.emplace(nr, nc, cnt);
                } else {
                    if (cnt + 1 > cost || vis[nr][nc][cnt + 1]) continue;
                    vis[nr][nc][cnt + 1] = true;
                    q.emplace(nr, nc, cnt + 1);
                }
            }
        }
    }
    return false;
}

int main() {
    FASTIO;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < n; ++j) {
            mp[i][j] = row[j] - '0';
        }
    }
    int l = -1, r = n * n + 1;
    while (l + 1 < r) {
        int m = (l + r) / 2;
        if (bfs(m)) r = m;
        else l = m;
    }
    cout << r << endl;
    return 0;
}
