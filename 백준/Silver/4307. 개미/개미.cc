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

int l, n;
vector<int> v;

pii solve() {
    int mi = 0, mx = 0;
    for (auto ant : v) {
        mi = max(mi, min(ant, l - ant));
        mx = max(mx, max(ant, l - ant));
    }
    return { mi, mx };
}

int main() {
    FASTIO;
    int t;
    cin >> t;
    while (t--) {
        cin >> l >> n;
        v.clear();
        for (int i = 0; i < n; ++i) {
            int ant;
            cin >> ant;
            v.emplace_back(ant);
        }
        pii p = solve();
        cout << p.first << ' ' << p.second << endl;
    }
    return 0;
}