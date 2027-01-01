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

int r, c;
char mp[500][500];
vector<pii> wolf;

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, -1, 0, 1};

bool solve() {
    for (auto w : wolf) {
        for (int i = 0; i < 4; ++i) {
            int nr = w.first + dr[i];
            int nc = w.second + dc[i];
            if (0 <= nr && nr < r && 0 <= nc && nc < c) {
                if (mp[nr][nc] == 'S') return false;
                if (mp[nr][nc] == '.') mp[nr][nc] = 'D';
            }
        }
    }
    return true;
}

int main() {
    FASTIO;
    cin >> r >> c;
    for (int i = 0; i < r; ++i) {
        string row;
        cin >> row;
        for (int j = 0; j < c; ++j) { 
            mp[i][j] = row[j];
            if (mp[i][j] == 'W') wolf.emplace_back(i, j);
        }
    }
    bool res = solve();
    cout << res << endl;
    if (!res) return 0;
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            cout << mp[i][j];
        }
        cout << endl;
    }
    return 0;
}