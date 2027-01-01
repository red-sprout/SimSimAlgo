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

int n, idx[500'001];
vector<pii> v;
deque<pii> stk;

int main() {
    FASTIO;
    cin >> n;
    v.reserve(n);
    for (int i = 1; i <= n; ++i) {
        int h;
        cin >> h;
        v.emplace_back(h, i);
    }
    for (int i = 0; i < n; ++i) {
        auto p = v[i];
        while (!stk.empty()) {
            auto [h, num] = stk.back();
            if (h > p.first) break;
            stk.pop_back();
        }
        idx[p.second] = stk.empty() ? 0 : stk.back().second;
        stk.push_back(p);
    }
    for (int i = 1; i <= n; ++i) cout << idx[i] << ' ';
    cout << endl;
    return 0;
}