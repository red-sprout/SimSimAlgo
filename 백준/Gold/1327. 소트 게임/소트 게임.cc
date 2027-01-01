#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pis = pair<int, string>;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n, k;
unordered_set<string> vis;

int bfs(string s, string t) {
    queue<pis> q;
    q.emplace(0, s);
    vis.insert(s);
    while(!q.empty()) {
        auto [cnt, cur] = q.front();
        q.pop();
        if (cur == t) return cnt;
        for (int i = 0; i < n - k + 1; ++i) {
            string nxt = cur;
            for (int j = 0; j < k / 2; ++j) swap(nxt[i + j], nxt[i + k - 1 - j]);
            if (vis.find(nxt) == vis.end()) {
                q.emplace(cnt + 1, nxt);
                vis.insert(nxt);
            }
        }
    }
    return -1;
}

int main() {
    FASTIO;
    cin >> n >> k;
    vector<int> idx(n);
    for (int i = 0; i < n; ++i) {
        int num;
        cin >> num;
        idx[num - 1] = i;
    }
    string s, t;
    s.reserve(n);
    t.reserve(n);
    for (int i = 0; i < n; ++i) {
        s.push_back(char(idx[i] + '0'));
        t.push_back(char(i + '0'));
    }
    cout << bfs(s, t) << endl;
    return 0;
}
