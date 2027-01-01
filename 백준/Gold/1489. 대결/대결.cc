#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using i128 = __int128_t;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n;
vector<int> a, b;
vector<int> cnt(1001);

int get_nearest(int val) {
    int ret = -1;
    for (int i = 0; i < val; ++i) {
        if (cnt[i]) ret = i;
    }
    return ret;
}

int main() {
    FASTIO;
    cin >> n;
    a.resize(n), b.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        ++cnt[b[i]];
    }
    sort(a.begin(), a.end());
    queue<int> q;
    int res = 0;
    for (int i = 0; i < n; ++i) {
        int idx = get_nearest(a[i]);
        if (idx == -1) {
            q.push(a[i]);
        } else {
            --cnt[idx];
            res += 2;
        }
    }
    while (!q.empty()) {
        int idx = q.front();
        q.pop();
        if (cnt[idx] > 0) {
            --cnt[idx];
            res += 1;
        }
    }
    cout << res << '\n';
    return 0;
}
