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

deque<int> pos[10];
int del[10];

int main() {
    FASTIO;
    string s, t, ans;
    cin >> s >> t;
    for (int i = 0; i < s.size(); ++i) pos[s[i] - '0'].emplace_back(i);
    for (char c : t) ++del[c - '0'];

    int cur = 0;
    int len = s.size() - t.size();
    ans.reserve(len);
    while (ans.size() < len) {
        int lim = s.size();
        for (int i = 0; i < 10; ++i) {
            if (pos[i].size() > del[i]) {
                lim = min(lim, pos[i][del[i]]);
            }
        }

        int target = 0;
        for (int i = 9; i >= 0; --i) {
            if (pos[i].size() <= del[i]) continue;
            if (pos[i].front() <= lim) {
                target = pos[i].front();
                break;
            }
        }

        while (cur < target) {
            int x = s[cur] - '0';
            pos[x].pop_front();
            --del[x];
            ++cur;
        }

        ans += s[cur];
        pos[s[cur] - '0'].pop_front();
        ++cur;
    }
    
    cout << ans << '\n';
    return 0;
}