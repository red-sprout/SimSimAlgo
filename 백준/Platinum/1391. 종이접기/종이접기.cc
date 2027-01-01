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

int n;
vector<int> a;
vector<pii> info[2];

bool overlap(const pii &p1, const pii & p2) {
    int p1_min = min(p1.first, p1.second);
    int p1_max = max(p1.first, p1.second);
    int p2_min = min(p2.first, p2.second);
    int p2_max = max(p2.first, p2.second);
    return (p2_min < p1_min && p1_min < p2_max && p2_max < p1_max)
        || (p1_min < p2_min && p2_min < p1_max && p1_max < p2_max);
}

bool solve() {
    info[0].clear();
    info[1].clear();
    for (int i = 0; i < n - 1; ++i) {
        int idx = i & 1;
        pii cur = {a[i], a[i + 1]};
        for (auto p : info[idx]) {
            if (overlap(p, cur)) return false;
        }
        info[idx].push_back(cur);
    }
    return true;
}

int main() {
    FASTIO;
    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        a.clear();
        a.reserve(n);
        for (int i = 0; i < n; ++i) {
            int num;
            cin >> num;
            a.emplace_back(num);
        }
        cout << (solve() ? "YES" : "NO") << endl;
    }
    return 0;
}