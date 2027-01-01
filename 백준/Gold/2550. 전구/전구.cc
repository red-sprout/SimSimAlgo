#include <bits/stdc++.h>

using namespace std;

#define FASTIO ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define endl '\n'

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using i128 = __int128_t;

constexpr int INF = 0x3f3f3f3f;
constexpr ll LINF = 0x3f3f3f3f3f3f3f3fLL;
constexpr int MOD = 1'000'000'007;

int n, bb[10'001];
vector<int> sw, buf, lis, idx;

int search(int l, int r, int t) {
    while (l + 1 < r) {
        int m = l + (r - l) / 2;
        if (lis[m] < t) l = m;
        else r = m;
    }
    return r;
}

void set_lis() {
    lis.reserve(n);
    lis.emplace_back(buf[0]);
    idx.resize(n);
    for (int i = 1; i < n; ++i) {
        int t = buf[i];
        if (lis[lis.size() - 1] < t) {
            lis.emplace_back(t);
            idx[i] = lis.size() - 1;
        } else {
            int j = search(-1, lis.size(), t);
            lis[j] = t;
            idx[i] = j;
        }
    }
}

vector<int> trace() {
    vector<int> ret;
    int j = lis.size() - 1;
    for (int i = n - 1; i >= 0 && j >= 0; --i) {
        if (idx[i] == j) {
            ret.emplace_back(sw[i]);
            --j;
        }
    }
    reverse(ret.begin(), ret.end());
    return ret;
}

int main() {
    FASTIO;
    cin >> n;
    sw.resize(n);
    for (int i = 0; i < n; ++i) cin >> sw[i];
    for (int j = 0; j < n; ++j) {
        int x;
        cin >> x;
        bb[x] = j + 1;
    }
    buf.reserve(n);
    for (auto& i : sw) {
        buf.emplace_back(bb[i]);
    }
    set_lis();
    vector<int> res = trace();
    sort(res.begin(), res.end());

    cout << res.size() << endl;
    for (auto& x : res) cout << x << " ";
    cout << endl;
    return 0;
}
